#pragma once

#include "device.h"

// Output devices listen for commands from the hub and control hardware
class OutputDevice : public Device
{
public:
    OutputDevice(const std::string &hubIp, int hubPort,
                 const std::string &idPrefix, int listenPort);
};
