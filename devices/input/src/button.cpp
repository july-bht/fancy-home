#include "button.h"

Button::Button(const std::string &chipPath, unsigned int pin)
    : line(chipPath, pin, GpioLine::Direction::Input) {}

bool Button::isOpen() const
{
    return line.isOpen();
}

int Button::pollPress()
{
    int value = line.read();
    if (value < 0)
    {
        return -1;
    }

    // Pull-up: when the button is pressed, the pin is pulled low
    bool pressed = (value == 0);
    bool newPress = pressed && !wasPressed;
    wasPressed = pressed;

    return newPress ? 1 : 0;
}
