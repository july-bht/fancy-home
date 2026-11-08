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
#define MAX 1024

bool UdpListener::start()
{
    if (running_)
    {
        return false;
    }

    // Create socket and bind it here.
    // Store the descriptor in socket_fd_.
    // Return false if socket() or bind() fails.

    running_ = true;
    worker_ = std::thread(&UdpListener::run, this);
    return true;
}

void UdpListener::run()
{
    while (running_)
    {
        char buffer[MAX];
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

        buffer[received] = '\0';

        std::cout << "Received message from client: "
                  << buffer << '\n';
    }
}

void UdpListener::stop()
{
    running_ = false;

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