#include "button.h"
#include <chrono>

static constexpr std::chrono::milliseconds DEBOUNCE_INTERVAL(50);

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

    if (newPress)
    {
        auto now = std::chrono::steady_clock::now();
        if (lastAcceptedPress == std::chrono::steady_clock::time_point{} || // first press ever is always accepted
            (now - lastAcceptedPress) >= DEBOUNCE_INTERVAL)
        {
            lastAcceptedPress = now;
            return 1;
        }
    }
    return 0; // bounce: suppressed, but wasPressed was already updated
}
