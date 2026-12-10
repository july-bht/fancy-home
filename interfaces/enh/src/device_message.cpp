#include "../inc/device_message.h"
#include <arpa/inet.h>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <vector>

void sendMessage(int socket, const std::vector<char> &payload, sockaddr_in &destinationAddr)
{

    ssize_t bytes_send =
        sendto(socket, payload.data(), payload.size(), 0, (sockaddr *)&destinationAddr, sizeof(destinationAddr));

    if (bytes_send < 0)
    {
        perror("error recv()");
    }

    if (bytes_send != payload.size())
    {
        std::cout << "error could not send the entire payload \n";
    }

    std::cout << "bytes send: " << bytes_send << "\n";
}

ssize_t recieveMessage(int socket, std::vector<char> &payload, sockaddr_in &senderAddr)
{

    socklen_t adress_length = sizeof(senderAddr);

    ssize_t bytes_recieved =
        recvfrom(socket, payload.data(), payload.size(), 0, (sockaddr *)&senderAddr, &adress_length);

    if (bytes_recieved < 0)
    {
        perror("error recvfrom()");
    }

    if (bytes_recieved != payload.size())
    {
        std::cout << "error could not recieve the entire payload \n";
    }

    std::cout << "bytes recieved: " << bytes_recieved << "\n";

    return bytes_recieved;
}

std::vector<char> toVector(const IOmessage &message)
{

    // uint32_t = 4 bytes
    // char[16] = 16 bytes

    // Network byte order conversion for the value
    const uint32_t value = htonl(message.value);

    std::vector<char> buffer(sizeof(message));
    std::memcpy(buffer.data(), message.deviceID, 16);
    std::memcpy(buffer.data() + 16, &value, sizeof(value));

    return buffer;
}
