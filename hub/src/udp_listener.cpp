// Server side implementation of UDP client-server model
#include "../inc/udp_listener.h"
#include "../../config/device_config.h"
#include "../../interfaces/enh/inc/device_message.h"
#include "../inc/device.h"
#include "../inc/device_registry.h"
#include <arpa/inet.h>
#include <bits/stdc++.h>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#define ID_SIZE 16
#define VALUE_SIZE 4
#define PACKET_SIZE (ID_SIZE + VALUE_SIZE) // in bytes

UdpListener::UdpListener(device_registry &device_registry, serverConnection &server) : device_registry_(device_registry), server_(server)
{

}

bool UdpListener::start()
{
    // Create a UDP socket.
    socket_fd_ = socket(AF_INET, SOCK_DGRAM, 0);
    if (socket_fd_ < 0)
    {
        perror("socket failed");
        return false;
    }

    // Bind the socket to the specified port on all available interfaces.
    sockaddr_in server_address{};
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(config::HUB_UDP_PORT);

    if (bind(socket_fd_, reinterpret_cast<sockaddr *>(&server_address), sizeof(server_address)) < 0)
    {
        perror("bind failed");
        close(socket_fd_);
        socket_fd_ = -1;
        return false;
    }

    std::cout << "Conncetion established successfully \n";

    running_ = true;

    worker_ = std::thread(&UdpListener::run, this);
    send_worker_ = std::thread(&UdpListener::sendToOutputDevices, this);
    // std::cout << "joined \n";

    return true;
}

void UdpListener::sendToOutputDevices()
{
    // while loop to send multiple messages to output devices as long as running_ is true
    while (running_)
    {
        // Sleeps until an input event sets send_ or stop() clears running_.
        std::unique_lock<std::mutex> lock(mtx); // take lock
        cv.wait(lock, [this] { return send_ || !running_; });

        // stop() requested: leave the loop so join() in stop() completes
        if (!running_)
        {
            return;
        }
        std::string device_id = currentInputId;

        auto output_devices = device_registry_.getInputDeviceById(device_id)->getPref().output_devices;
        for (const auto &device : output_devices)
        {

            if (idToIp.find(device) != idToIp.end())
            {

                IOmessage message;
                auto id = device->getId();

                std::memcpy(message.deviceID, id.c_str(), sizeof(message.deviceID));

                if (device->getId().rfind("DISP", 0) == 0)
                {
                    // The hub forwards the event value unchanged: the display
                    // device owns the formatting
                    message.value = currentInputValue;
                }
                else
                {
                    // to toggle the light on/off when button is pressed multiple times, we need to remember what was
                    // sent last time
                    uint32_t last = lastSentValues_[id]; // default 0 = off on first event
                    message.value = (last == 1) ? 0 : 1;
                    lastSentValues_[id] = message.value; // store last sent value
                }

                std::string ip_adress = idToIp.at(device);

                std::vector<char> payloadVector = toVector(message);

                sockaddr_in output_device = {};

                output_device.sin_family = AF_INET;
                output_device.sin_port = htons(config::OUTPUT_UDP_PORT);
                output_device.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
                if (inet_pton(AF_INET, ip_adress.c_str(), &output_device.sin_addr) <= 0)
                {
                    std::cerr << "Invalid IP address\n";
                    continue;
                }

                std::cout << "from: " << currentInputId << " to " << device->getId() << " ip: " << ip_adress << "\n";

                sendMessage(socket_fd_, payloadVector, output_device);

                if (id.rfind("LGHT", 0)==0)
            {
                server_.eventToServer(id, message.value == 1 ? 1 : 0, false);
            }

                // get values back

                // uint32_t unpackedTime;
                // double unpackedValue;
                // std::memcpy(&unpackedTime, buffer.data() + 16, sizeof(uint32_t));
                // std::memcpy(&unpackedValue, buffer.data() + 20, sizeof(double));
            }
            else
            {
                std::cout << "ip adress of output device is not known \n";
            }
        }

        // Event handled: clear the flag so the next input event can set it again
        send_ = false;
    }
}

void UdpListener::run()
{
    // recvfrom() blocks here until a UDP datagram arrives or the listener stops.

    // std::unique_lock<std::mutex> lock(mtx);
    // cv.wait(lock, [this] {return !send_; });
    // running_

    while (running_)
    {
        std::cout << "test \n";

        unsigned char buffer[PACKET_SIZE + 1];
        sockaddr_in client_address{};
        socklen_t address_length = sizeof(client_address);
        std::vector<char> payload(PACKET_SIZE);
        ssize_t recieved;
        char device_id[16];
        uint32_t value;

        recieved = recieveMessage(socket_fd_, payload, client_address);

        if (recieved != PACKET_SIZE)
        {
            std::cerr << "Ignoring UDP packet of unexpected size: " << recieved << " bytes\n";
            continue;
        }

        // get ip adress;
        char buf[sizeof(client_address)];

        inet_ntop(AF_INET, &client_address.sin_addr, buf, sizeof(client_address));

        // get device id
        std::memcpy(device_id, payload.data(), 16);
        std::memcpy(&value, payload.data() + sizeof(device_id), sizeof(uint32_t));
        value = ntohl(value); // convert to network byte order

        std::string ip_adress(buf);

        const std::string id(payload.data(), ID_SIZE);

        if (id.substr(0, 4) == "TEMP" || id.substr(0, 4) == "BUTN")
        {
            if (device_registry_.getInputDeviceById(device_id) == nullptr)
            {
                device_registry_.addInputDevice(device_id);
            }
            if (id.substr(0, 4) == "BUTN"){
                server_.eventToServer(device_id, value == 1 ? 1 : 0, true);
            }

            // The temperature device sends degrees * 100 (2150 = 21.50)
            if (id.substr(0, 4) == "TEMP"){
                server_.sensorToServer(device_id, static_cast<int32_t>(value));
            }

            auto output_devices = device_registry_.getInputDeviceById(device_id)->getPref().output_devices;

            if (!output_devices.empty())
            {

                {
                    std::unique_lock<std::mutex> lock(mtx);
                    // awaken thread
                    currentInputId = device_id;
                    currentInputValue = value;

                    send_ = true;
                }
                cv.notify_one();
            }
            else
            {
                std::cout << "This input device is not connected to any output devices \n";
            }
        }
        else if (id.substr(0, 4) == "LGHT" || id.substr(0, 4) == "DISP")
        {
            if (device_registry_.getOutputDeviceById(device_id) == nullptr)
            {
                device_registry_.addOutputDevice(device_id);
            }

            idToIp[device_registry_.getOutputDeviceById(device_id)] = ip_adress;
            std::cout << device_registry_.getOutputDeviceById(device_id)->getId() << " --> " << ip_adress << "\n";

            // Send akcnowledgment back to the output device
            IOmessage ack{};
            std::memcpy(ack.deviceID, device_id, sizeof(ack.deviceID));
            ack.value = 0xFFFFFFFE;
            sendMessage(socket_fd_, toVector(ack), client_address);

        }
        else
        {

            std::cout << "error not valid id \n";
        }
    }
}

void UdpListener::stop()
{
    running_ = false;
    cv.notify_all(); // wakes send_worker_ so it can finish

    // Closing the socket releases a worker blocked inside recvfrom().
    if (socket_fd_ >= 0)
    {
        close(socket_fd_);
        socket_fd_ = -1;
    }

    if (worker_.joinable())
    {
        worker_.join();
    }

    if (send_worker_.joinable())
    {
        send_worker_.join();
    }
}

UdpListener::~UdpListener()
{
    std::cout << "destructor called \n";
    stop();
}

// bool UdpListener::isHeaderValid(const MessageHeader& header) {
//     return (header.payload_size <= PACKET_SIZE);
// }