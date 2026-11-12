#ifndef BUTTON_H
#define BUTTON_H

#include <string>
#include "gpio.h"
#include <chrono>

// Button class that uses GpioLine to handle button input
class Button
{
public:
    Button(const std::string &chipPath, unsigned int pin);

    bool isOpen() const;

    // Non-blocking check for a new press (falling edge).
    // Returns 1 on a new press, 0 if nothing changed, -1 on GPIO error.
    int pollPress();

private:
    GpioLine line;
    bool wasPressed = false;
    std::chrono::steady_clock::time_point lastAcceptedPress{}; // epoch = never accepted yet
};

#endif
