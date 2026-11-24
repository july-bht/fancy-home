#ifndef DEVICE_H
#define DEVICE_H

#include <string>
#include <netinet/in.h> // sockaddr_in
#include <cstdint>

constexpr uint32_t ACK_VALUE = 0xFFFFFFFE;

class Device
{
public:
    Device(const std::string &hubIp, int hubPort, const std::string &idPrefix);
    virtual ~Device();
    virtual void run() = 0;

    Device(const Device &) = delete;
    Device &operator=(const Device &) = delete;

protected:
    // Sends a 20-byte message: 16-byte device ID + 4-byte value (big-endian)
    bool sendToHub(uint32_t value);
    // Reads a 20-byte message and stores the value
    bool receiveFromHub(uint32_t &value);
    // Binds the socket to a local port
    bool bindPort(int port);

    // Sets the receive timeout for the socket
    bool setReceiveTimeout(int seconds);

    std::string deviceId;

private:
    int udpSocket = -1;
    sockaddr_in hubAddress{};
};

#endif // DEVICE_H