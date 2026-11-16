#pragma once

#include"device.h"

class OutputDevice : public Device
{
public:
    OutputDevice(const std::string &hubIp, int hubPort,
                 const std::string &idPrefix, int listenPort);
};
