// Button reads a push button connected to a GPIO pin.
// Wiring: one side of the button to the GPIO pin, the other side to GND.

#ifndef BUTTON_H
#define BUTTON_H

#include <chrono>
#include <string>
#include "gpio.h"

class Button {
public:
    // Opens the GPIO pin the button is connected to
    Button(const std::string& chipPath, unsigned int pin);

    // True if the pin was opened without errors
    bool isOpen() const;

    // Waits until the button is pressed, then returns true.
    // Bouncing is filtered out, so one press only counts once.
    // Returns false if the pin can not be read.
    bool waitForPress();

private:
    GpioLine line;               // The GPIO pin
    bool rawPressed = false;     // What the pin said last time (can be bouncing)
    bool stablePressed = false;  // The real state, after bouncing has stopped
    std::chrono::steady_clock::time_point lastChange;  // When the pin last changed
};

#endif
