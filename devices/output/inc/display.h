#ifndef DISPLAY_H
#define DISPLAY_H

#include <cstdio>
#include "I2Cdriver.hpp"
#include "SSD1306_OLED.hpp"

// SSD1306 OLED (128x32) over I2C, reusing the SSD1306_OLED_RPI library
// and the I2CDriver from the space shooter project.
class Display
{
public:
    Display();

    bool isOpen() const;

    // Wipes the screen
    void clear();

    // Shows the value as plain digits, exactly as received from the hub.
    void showValue(uint32_t value);

private:
    // Declaration order matters: the SSD1306 holds a reference to the driver,
    // so the driver must be destroyed last.
    I2CDriver i2cDriver;
    SSD1306 oled;
    uint8_t screenBuffer[128 * (32 / 8)];
    bool started = false;
};

#endif
