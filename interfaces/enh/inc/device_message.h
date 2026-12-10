#ifndef DEVICE_MESSAGE_H
#define DEVICE_MESSAGE_H

#include <cstdint>
#include <vector>
#include <netinet/in.h>

// if id contains "BUTN-xxxxxxxxxx" --> Input enhed, if "LIGH-xxxxxxxxx" --> Out put

struct IOmessage
{
    char deviceID[16]{};
    uint32_t value; // cast fra double til uint32_t
};

static_assert(sizeof(IOmessage) == 20, "IO message must be 20 bytes");

std::vector<char> toVector(const IOmessage &message);
ssize_t recieveMessage(int socket, std::vector<char> &payload, sockaddr_in &senderAddr);
void sendMessage(int socket, const std::vector<char> &payload, sockaddr_in &destinationAddr);

#endif // DEVICE_MESSAGE_H
