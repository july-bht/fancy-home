#ifndef TEMPERATURE_DEVICE_H
#define TEMPERATURE_DEVICE_H

#include <string>

#include "input_device.h"
#include "BMI160.hpp"

// Input device that periodically reads the temperature from the BMI160.
class TemperatureDevice : public InputDevice
{
public:
    TemperatureDevice(const std::string &hubIp, int hubPort);

    void run() override;

private:
    BMI160 sensor;
};

#endif // TEMPERATURE_DEVICE_H
