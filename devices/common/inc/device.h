#pragma once
#include <string>
#include <netinet/in.h> // sockaddr_in
#include <cstdint>

class Device
{
public:
    Device(const std::string &hubIp, int hubPort, const std::string &idPrefix);
    virtual ~Device();
    virtual void run() = 0;

    Device(const Device &) = delete;
    Device &operator=(const Device &) = delete;

protected:
    // Message format (device -> hub):
    //   bytes 0-15 : device ID, 15 characters + '\0' (fixed 16-byte field)
    //   bytes 16-19: value, uint32_t in network byte order (big-endian)
    bool sendToHub(uint32_t value);
    // Needs to be correct format to be accepted by the device
    bool receiveFromHub(uint32_t &value);
    bool bindPort(int port);

    std::string deviceId;

private:
    int udpSocket = -1;
    sockaddr_in hubAddress{};
};