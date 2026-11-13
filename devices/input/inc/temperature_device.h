#pragma once

#include <string>

#include "input_device.h"
#include "BMI160.hpp"

// Input device that periodically reads the temperature from the BMI160.
class TemperatureSensorDevice : public InputDevice
{
public:
    TemperatureSensorDevice(const std::string &hubIp, int hubPort);

    void run() override;

private:
    BMI160 sensor;
};
