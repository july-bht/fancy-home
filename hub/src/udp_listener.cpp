// Server side implementation of UDP client-server model
#include "udp_listener.h"
#include "device.h"
#include "device_registry.h"
#include <bits/stdc++.h>
#include <unistd.h>
#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>

#define PORT 8008
#define ID_SIZE 16
#define VALUE_SIZE 4
#define PACKET_SIZE (ID_SIZE + VALUE_SIZE) // in bytes

UdpListener::UdpListener(device_registry &device_registry)
    : device_registry_(device_registry)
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
    server_address.sin_port = htons(PORT);

    if (bind(
            socket_fd_,
            reinterpret_cast<sockaddr *>(&server_address),
            sizeof(server_address)) < 0)
    {
        perror("bind failed");
        close(socket_fd_);
        socket_fd_ = -1;
        return false;
    }

    running_ = true;
    worker_ = std::thread(&UdpListener::run, this);
    return true;
}

void UdpListener::run()
{
    // recvfrom() blocks here until a UDP datagram arrives or the listener stops.
    while (running_)
    {
        // Receive one extra byte so oversized datagrams can be rejected.
        unsigned char buffer[PACKET_SIZE + 1];
        sockaddr_in client_address{};
        socklen_t address_length = sizeof(client_address);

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
                input_device* new_input_device = new input_device(device_id);
                device_registry_.addInputDevice(new_input_device);
            }
            else if (device_id.rfind("LGHT", 0) == 0 || device_id.rfind("DISP", 0) == 0)
            {
                output_device* new_output_device = new output_device(device_id);
                device_registry_.addOutputDevice(new_output_device);
            }
        }

        // print out deviceId + value
        std::cout << "Received: " << device_id << " " << value << "\n";

        // ACK: echo sender deviceId back with value 0xFFFFFFFE for acknowledgment
        uint32_t ack_value = htonl(0xFFFFFFFE);
        unsigned char ack_buffer[PACKET_SIZE];
        std::memcpy(ack_buffer, device_id.c_str(), std::min(device_id.size(), static_cast<size_t>(ID_SIZE)));
        std::memcpy(ack_buffer + ID_SIZE, &ack_value, VALUE_SIZE);
        sendto(socket_fd_, ack_buffer, PACKET_SIZE, 0, reinterpret_cast<sockaddr *>(&client_address), address_length);
    }
}

void UdpListener::stop()
{
    running_ = false;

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
}

UdpListener::~UdpListener()
{
    stop();
}