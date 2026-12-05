#include "output_device.h"
#include <stdexcept>
#include <string>
#include <iostream> 

OutputDevice::OutputDevice(const std::string &hubIp, int hubPort,
                           const std::string &idPrefix, int listenPort)
    : Device(hubIp, hubPort, idPrefix)
{
    if (!bindPort(listenPort))
    {
        throw std::runtime_error("Failed to bind UDP port " + std::to_string(listenPort));
    }
}

void OutputDevice::announceToHub()
{
    // Each attempt waits at most 1 second for an acknowledgment
    setReceiveTimeout(1);

    for (int attempt = 0; attempt < 5; ++attempt)
    {
        sendToHub(0); // hello: only the device ID matters

        uint32_t value = 0;
        if (receiveFromHub(value) && value == ACK_VALUE)
        {
            setReceiveTimeout(30); // timeout for sending new announcement
            std::cout << deviceId << " registered with hub" << std::endl;
            return;
        }
        // timeout or unexpected datagram, try again
    }

    setReceiveTimeout(30); // restore timeout for sending new announcement
    std::cerr << deviceId << ": no ACK from hub, continuing anyway" << std::endl;
}