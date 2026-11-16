#pragma once

#include "output_device.h"
#include "light.h"

class LightDevice : public OutputDevice
{
public:
    LightDevice(const std::string &hubIp, int hubPort);

    void run() override;

private:
    Light light;
};
