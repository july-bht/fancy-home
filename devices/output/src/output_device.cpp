#include "output_device.h"
#include <stdexcept>
#include <string>

OutputDevice::OutputDevice(const std::string &hubIp, int hubPort,
                           const std::string &idPrefix, int listenPort)
    : Device(hubIp, hubPort, idPrefix)
{
    if (!bindPort(listenPort))
    {
        throw std::runtime_error("Failed to bind UDP port " + std::to_string(listenPort));
    }
}