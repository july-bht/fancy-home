// Server side implementation of UDP client-server model
#include <bits/stdc++.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include "udp_listener.h"

#define PORT 8008
#define ID_SIZE 16 
#define VALUE_SIZE 2
#define PACKET_SIZE (ID_SIZE + VALUE_SIZE) // in bytes

bool UdpListener::start()
{
    // Create and bind the socket before starting the worker so the thread
    // always starts with a valid socket descriptor.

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

        // The protocol uses the first 16 bytes for the device ID.
        const std::string device_id(
            reinterpret_cast<const char *>(buffer), ID_SIZE);

        // The value is a two-byte unsigned integer in network byte order.
        uint16_t network_value;
        memcpy(&network_value, buffer + ID_SIZE, VALUE_SIZE);
        const uint16_t value = ntohs(network_value);

        std::cout << "Received message from client: ID=" << device_id
                  << ", value=" << value << '\n';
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