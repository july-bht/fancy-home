#include "device.h"
#include "device_setup.h"
#include <cstdint>
#include <cstring>      // std::memcpy
#include <stdexcept>    // std::runtime_error
#include <sys/socket.h> // socket, AF_INET, SOCK_DGRAM
#include <arpa/inet.h>  // inet_pton, htons
#include <unistd.h>     // close
#include <sys/time.h>   // timeval, SO_RCVTIMEO

namespace
{
    constexpr std::size_t ID_FIELD_SIZE = 16;   // 15 characters + '\0'
    constexpr std::size_t VALUE_FIELD_SIZE = 4; // uint32_t
    constexpr std::size_t MESSAGE_SIZE = ID_FIELD_SIZE + VALUE_FIELD_SIZE;
}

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

    uint8_t message[ID_FIELD_SIZE + VALUE_FIELD_SIZE];

    // The device ID is 15 characters + '\0' = exactly 16 bytes
    std::memcpy(message, deviceId.c_str(), ID_FIELD_SIZE);

    // Value in network byte order (big-endian)
    uint32_t networkValue = htonl(value);
    std::memcpy(message + ID_FIELD_SIZE, &networkValue, VALUE_FIELD_SIZE);

    ssize_t sent = sendto(udpSocket, message, sizeof(message), 0,
                          reinterpret_cast<const sockaddr *>(&hubAddress), sizeof(hubAddress));
    return sent == static_cast<ssize_t>(sizeof(message));
}

bool Device::bindPort(int port)
{
    sockaddr_in local{};
    local.sin_family = AF_INET;
    local.sin_addr.s_addr = htonl(INADDR_ANY); // listen on all interfaces
    local.sin_port = htons(port);

    return bind(udpSocket, reinterpret_cast<const sockaddr *>(&local), sizeof(local)) == 0;
}

bool Device::setReceiveTimeout(int seconds)
{
    timeval timeout{};
    timeout.tv_sec = seconds;
    timeout.tv_usec = 0;
    return setsockopt(udpSocket, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == 0;
}

bool Device::receiveFromHub(uint32_t &value)
{
    uint8_t message[MESSAGE_SIZE];

    while (true)
    {
        ssize_t received = recvfrom(udpSocket, message, sizeof(message), 0, nullptr, nullptr);
        if (received < 0)
        {
            return false; // real socket error
        }
        if (received != static_cast<ssize_t>(MESSAGE_SIZE))
        {
            continue; // malformed, ignore
        }
        if (std::memcmp(message, deviceId.c_str(), ID_FIELD_SIZE) != 0)
        {
            continue; // addressed to another device, ignore
        }

        uint32_t networkValue;
        std::memcpy(&networkValue, message + ID_FIELD_SIZE, VALUE_FIELD_SIZE);
        value = ntohl(networkValue);
        return true;
    }
}