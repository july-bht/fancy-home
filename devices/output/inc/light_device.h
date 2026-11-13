#pragma once

#include "output_device.h"
#include "light.h"

// Output device that turns the light on or off when the hub says so
class LightDevice : public OutputDevice
{
public:
    LightDevice(const std::string &hubIp, int hubPort);

    void run() override;

private:
    Light light;
};
