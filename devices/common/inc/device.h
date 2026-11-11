#pragma once
#include <string>
#include <netinet/in.h> // sockaddr_in

class Device
{
public:
    Device(const std::string &hubIp, int hubPort, const std::string &idPrefix);
    virtual ~Device();
    virtual void run() = 0;

    Device(const Device &) = delete;
    Device &operator=(const Device &) = delete;

protected:
    bool sendToHub(const std::string &message);
    std::string deviceId;

private:
    int udpSocket = -1;
    sockaddr_in hubAddress{};
};