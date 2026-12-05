#ifndef OUTPUT_DEVICE_H
#define OUTPUT_DEVICE_H

#include "device.h"


// Output devices listen for commands from the hub and control hardware
class OutputDevice : public Device
{
public:
    OutputDevice(const std::string &hubIp, int hubPort,
                 const std::string &idPrefix, int listenPort);

    // Registers the device with the hub and waits for acknowledgment
    void announceToHub();
};
#endif // OUTPUT_DEVICE_H
