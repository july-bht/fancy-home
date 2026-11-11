#include "device.h"
#include "device_setup.h"
#include <stdexcept>    // std::runtime_error
#include <sys/socket.h> // socket, AF_INET, SOCK_DGRAM
#include <arpa/inet.h>  // inet_pton, htons
#include <unistd.h>     // close

Device::Device(const std::string &hubIp, int hubPort, const std::string &idPrefix)
{
    char id[16] = {};
    setDeviceID(getHardwareID(), idPrefix, id);
    deviceId = std::string(id);
    if (deviceId.empty())
    {
        throw std::runtime_error("Failed to generate device ID");
    }

    udpSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udpSocket < 0)
    {
        throw std::runtime_error("Failed to create UDP socket");
    }

    hubAddress.sin_family = AF_INET;
    hubAddress.sin_port = htons(hubPort);
    if (inet_pton(AF_INET, hubIp.c_str(), &hubAddress.sin_addr) != 1)
    {
        close(udpSocket);
        udpSocket = -1;
        throw std::runtime_error("Invalid hub IP: " + hubIp);
    }
}

Device::~Device()
{
    if (udpSocket >= 0)
    {
        close(udpSocket);
    }
}

bool Device::sendToHub(const std::string &message)
{
    ssize_t sent = sendto(udpSocket, message.c_str(), message.size(), 0,
                          reinterpret_cast<const sockaddr *>(&hubAddress), sizeof(hubAddress));
    return sent >= 0;
}