#include "button.h"
#include <chrono>
#include <thread>

static constexpr std::chrono::milliseconds POLL_INTERVAL(1);

Button::Button(const std::string &chipPath, unsigned int pin)
    : line(chipPath, pin, GpioLine::Direction::Input) {}

bool Button::isOpen() const
{
    return line.isOpen();
}

bool Button::waitForPress()
{
    while (true)
    {
        int value = line.read();
        if (value < 0)
        {
            return false;
        }

        // Pull-up: når knappen trykkes, trækkes pinnen lav
        bool pressed = (value == 0);
        bool newPress = pressed && !wasPressed;
        wasPressed = pressed;

        if (newPress)
        {
            return true;
        }
        std::this_thread::sleep_for(POLL_INTERVAL);
    }
}
