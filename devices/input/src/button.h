#ifndef BUTTON_H
#define BUTTON_H

#include <string>
#include "gpio.h"

// Trykknap mellem en GPIO-pin og GND (bruger intern pull-up)
class Button {
public:
    Button(const std::string& chipPath, unsigned int pin);

    bool isOpen() const;

    // Venter til knappen trykkes. Returnerer false ved GPIO-fejl.
    bool waitForPress();

private:
    GpioLine line;
    bool wasPressed = false;
};

#endif
