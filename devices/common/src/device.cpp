#include "device.h"
#include "device_setup.h"
#include <cstdint>
#include <cstring>       // std::memcpy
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

bool Device::sendToHub(uint32_t value)
{
    constexpr std::size_t ID_FIELD_SIZE = 16;    // 15 characters + '\0'
    constexpr std::size_t VALUE_FIELD_SIZE = 4;  // uint32_t

    uint8_t message[ID_FIELD_SIZE + VALUE_FIELD_SIZE];

    // Device ID: deviceId is 15 chars, c_str() adds the '\0' = exactly 16 bytes
    std::memcpy(message, deviceId.c_str(), ID_FIELD_SIZE);

    // Value in network byte order (big-endian)
    uint32_t networkValue = htonl(value);
    std::memcpy(message + ID_FIELD_SIZE, &networkValue, VALUE_FIELD_SIZE);

    ssize_t sent = sendto(udpSocket, message, sizeof(message), 0,
                          reinterpret_cast<const sockaddr *>(&hubAddress), sizeof(hubAddress));
    return sent == static_cast<ssize_t>(sizeof(message));
}