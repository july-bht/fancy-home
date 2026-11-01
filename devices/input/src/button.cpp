#include "button.h"
#include <thread>

// How often we check the button
static constexpr std::chrono::milliseconds POLL_INTERVAL(1);

// Debounce time: when a button is pressed, the contacts bounce and the pin
// switches between 0 and 1 for a few milliseconds. We only trust a new value
// when the pin has kept it for this long. 20 ms removes the bouncing but is
// still short enough that fast presses (about 10 per second) all count.
static constexpr std::chrono::milliseconds DEBOUNCE_TIME(20);

Button::Button(const std::string& chipPath, unsigned int pin)
    : line(chipPath, pin, GpioLine::Direction::Input),
      lastChange(std::chrono::steady_clock::now()) {}

bool Button::isOpen() const {
    return line.isOpen();
}

bool Button::waitForPress() {
    // Keep checking the button until it is pressed
    while (true) {
        int value = line.read();
        if (value < 0) {
            return false;  // Could not read the pin
        }

        // The pin has a pull-up, so it reads 1 normally
        // and 0 when the button is pressed (connected to GND)
        bool pressed = (value == 0);
        auto now = std::chrono::steady_clock::now();

        if (pressed != rawPressed) {
            // The pin changed. It might be bouncing, so start the timer again
            rawPressed = pressed;
            lastChange = now;
        } else if (pressed != stablePressed && now - lastChange >= DEBOUNCE_TIME) {
            // The pin has kept the new value long enough, so it is real
            stablePressed = pressed;
            if (pressed) {
                return true;  // Button went from released to pressed
            }
        }

        // Wait a little before checking again
        std::this_thread::sleep_for(POLL_INTERVAL);
    }
}
