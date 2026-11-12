// Light controls an LED (or a relay) connected to a GPIO pin.
// The light is off when the program starts.

#ifndef LIGHT_H
#define LIGHT_H

#include <string>
#include "gpio.h"

class Light {
public:
    // Opens the GPIO pin the light is connected to
    Light(const std::string& chipPath, unsigned int pin);

    // True if the pin was opened without errors
    bool isOpen() const;

    // Turns the light on / off. Returns false if it fails
    bool turnOn();
    bool turnOff();

private:
    GpioLine line;  // The GPIO pin
};

#endif
