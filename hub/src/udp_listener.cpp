// Server side implementation of UDP client-server model
#include "../inc/udp_listener.h"
#include "../../config/device_config.h"
#include "../../interfaces/enh/inc/device_message.h"
#include "../inc/device.h"
#include "../inc/device_registry.h"
#include <arpa/inet.h>
#include <bits/stdc++.h>
#include <fcntl.h>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#define ID_SIZE 16
#define VALUE_SIZE 4
#define PACKET_SIZE (ID_SIZE + VALUE_SIZE) // in bytes

UdpListener::UdpListener(device_registry &device_registry) : device_registry_(device_registry)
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

    //worker_.join();

    return true;
}

void UdpListener::sendToOutputDevices()
{

    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [this] { return send_ || !running_; });
    if (!running_)
    {
        return;
    }
    std::string device_id = currentInputId;

    auto output_devices = device_registry_.getInputDeviceById(device_id)->getPref().output_devices;
    for (const auto &device : output_devices) {

        if (idToIp.find(device) != idToIp.end())
        {

            IOmessage message;
            auto id = device->getId();

            std::memcpy(message.deviceID, id.c_str(), sizeof(message.deviceID));
            message.value = static_cast<uint32_t>(device->getPref().value);

            std::string ip_adress = idToIp.at(device);

          
            std::vector<char> payloadVector = toVector(message);

            sockaddr_in output_device = {};

            output_device.sin_family = AF_INET;
            output_device.sin_port = htons(config::OUTPUT_UDP_PORT);
            output_device.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
            if (inet_pton(AF_INET, ip_adress.c_str(), &output_device.sin_addr) <= 0)
            {
                std::cerr << "Invalid IP address\n";
                return;
            }

            std::cout << "from: " << currentInputId << " to " << device->getId() << " ip: " << ip_adress << "\n";


            sendMessage(socket_fd_, payloadVector, output_device);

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
        

    send_ = false;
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

        if (recieved != PACKET_SIZE) {
             std::cerr << "Ignoring UDP packet of unexpected size: " << recieved << " bytes\n";
            continue;
        }

        // get ip adress;
        char buf[sizeof(client_address)];

        inet_ntop(AF_INET, &client_address.sin_addr, buf, sizeof(client_address));

        // get device id
        std::memcpy(device_id, payload.data(), 16);
        std::memcpy(&value, payload.data()+sizeof(device_id), sizeof(uint32_t));

        std::string ip_adress(buf);

     
        const std::string id(payload.data(), ID_SIZE);
        
    
        if (id.substr(0,4) == "TEMP" || id.substr(0,4) == "BUTN") {
            if (device_registry_.getInputDeviceById(device_id) == nullptr) {
                device_registry_.addInputDevice(device_id);
            }
            auto output_devices = device_registry_.getInputDeviceById(device_id)->getPref().output_devices;

            if (!output_devices.empty()) {

                // awaken thread
                currentInputId = device_id;

                {
                    std::unique_lock<std::mutex> lock(mtx);
                    send_ = true;
                }
                cv.notify_one();
            } else {
                std::cout << "This input device is not connected to any output devices \n";
            }
        }
        else if (id.substr(0,4) == "LGHT"|| id.substr(0,4) == "DISP") {
            if (device_registry_.getOutputDeviceById(device_id) == nullptr) {
                device_registry_.addOutputDevice(device_id);

            
            }

              
            idToIp[device_registry_.getOutputDeviceById(device_id)] = ip_adress;
            std::cout << device_registry_.getOutputDeviceById(device_id)->getId() << " --> " << ip_adress << "\n"; 

        } else {

            std::cout << "error not valid id \n";
        }


        // get value



        /*
            receivePayload(socket_fd_, payload);

            try
            {
                if (header.command == CommandType::INIT_OUTPUT_DEVICE)
                {
                    // handle init output _device
                    char device_id[16]{};
                    char ip_adress[15]{};

                    // mangler check hvis id findes i device_registry
                    std::memcpy(device_id, payload.data(), 16);

                    if (device_registry_.getOutputDeviceById(device_id) == nullptr)
                    {
                        device_registry_.addOutputDevice(device_id);
                    }

                    std::memcpy(ip_adress, payload.data() + 16, 15);

                    // bind device to ip adress
                    idToIp[device_registry_.getOutputDeviceById(device_id)] = ip_adress;
                    std::cout << "id: " << device_registry_.getOutputDeviceById(device_id)->getId() << " --> "
                              << idToIp.at(device_registry_.getOutputDeviceById(device_id)) << "\n";
                }
                else if (header.command == CommandType::INPUT_EVENT)
                {
                    std::cout << "command == INPUT_EVENT \n";
                    char device_id[16]{};
                    std::memcpy(device_id, payload.data(), 16);

                    if (device_registry_.getInputDeviceById(device_id) == nullptr)
                    {
                        device_registry_.addInputDevice(device_id);
                    }

                    // int action = payload[16]; ? 

                    std::cout << "recieved: device_id: " << device_id << "\n";

                    auto output_devices = device_registry_.getInputDeviceById(device_id)->getPref().output_devices;

                    if (!output_devices.empty())
                    {

                        // awaken thread
                        currentInputId = device_id;

                        {
                            std::unique_lock<std::mutex> lock(mtx);
                            send_ = true;
                        }
                        cv.notify_one();
                    }
                    else
                    {
                        std::cout << "this input device is not connected to any output devices\n";
                    }
                }
                else
                {
                    std::cout << "error unknown command type \n";
                }
            }
            catch (const std::exception &e)
            {
                std::cout << "Error: " << e.what() << "\n";
            }
        }
        /*
                const int received = recvfrom(
                    socket_fd_,
                    buffer,
                    sizeof(buffer) - 1,
                    0,
                    reinterpret_cast<sockaddr *>(&client_address),
                    &address_length);

                if (received < 0)
                {
                    if (running_)
                    {
                        perror("recvfrom failed");
                    }
                    break;
                }
       
                if (received != PACKET_SIZE)
                {
                    std::cerr << "Ignoring UDP packet of unexpected size: "
                              << received << " bytes\n";
                    continue;
                }

                // deviceId: bytes 0-15, stop at \0
                const std::string device_id(
                    reinterpret_cast<const char *>(buffer),
                    strnlen(reinterpret_cast<const char *>(buffer), ID_SIZE));

                if (device_id.empty())
                {
                    continue; // not valid format
                }

                // value: bytes 16-19
                uint32_t value = 0;
                std::memcpy(&value, buffer + ID_SIZE, VALUE_SIZE);
                value = ntohl(value);

                // register device if not already present in registry
                // prefix: TEMP/BUTT -> input, LGHT/DISP -> output
                if (device_registry_.getOutputDeviceById(device_id) == nullptr &&
                    device_registry_.getInputDeviceById(device_id) == nullptr)
                {
                    if (device_id.rfind("TEMP", 0) == 0 || device_id.rfind("BUTT", 0) == 0)
                    {
                        input_device new_input_device{device_id};
                        device_registry_.addInputDevice(&new_input_device);
                    }
                    else if (device_id.rfind("LGHT", 0) == 0 || device_id.rfind("DISP", 0) == 0)
                    {
                        output_device new_output_device{device_id};
                        device_registry_.addOutputDevice(&new_output_device);
                    }
                }

                // print out deviceId + value
                std::cout << "Received: " << device_id << " " << value << "\n";

                 */
        //  break;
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