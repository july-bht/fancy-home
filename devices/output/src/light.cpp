#include "light.h"

// Open the pin as an output (starts low = light off)
Light::Light(const std::string& chipPath, unsigned int pin)
    : line(chipPath, pin, GpioLine::Direction::Output) {}

bool Light::isOpen() const {
    return line.isOpen();
}

// High (1) = light on
bool Light::turnOn() {
    return line.write(1);
}

// Low (0) = light off
bool Light::turnOff() {
    return line.write(0);
}
