#ifndef DISPLAY_H
#define DISPLAY_H

#include <cstdio>
#include "I2Cdriver.hpp"
#include "SSD1306_OLED.hpp"

// SSD1306 OLED (128x32) connected over I2C
class Display
{
public:
    Display();

    bool isOpen() const;

    // Wipes the screen
    void clear();

    // Shows the value as digits on the screen
    void showValue(uint32_t value);

    // Shows a temperature as degrees C from a value in centi-degrees
    void showDegrees(int32_t centiDegrees);

private:
    I2CDriver i2cDriver;
    SSD1306 oled;
    uint8_t screenBuffer[128 * (32 / 8)];
    bool started = false;
};

#endif // DISPLAY_H
