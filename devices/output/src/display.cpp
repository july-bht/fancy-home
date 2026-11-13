#include "display.h"

Display::Display()
    : oled(128, 32, i2cDriver)
{
    if (!i2cDriver.isOpen())
    {
        return; // isOpen() will report false
    }

    // Same boot sequence as the space shooter main
    if (!oled.OLEDSetBufferPtr(128, 32, screenBuffer, sizeof(screenBuffer)))
    {
        return;
    }
    oled.OLEDbegin(0x3c); // initialize the OLED
    started = true;
}

bool Display::isOpen() const
{
    return started && i2cDriver.isOpen();
}

void Display::clear()
{
    oled.OLEDclearBuffer();
    oled.OLEDupdate();
}

void Display::showValue(uint32_t value)
{
    oled.OLEDclearBuffer();
    oled.setTextColor(WHITE);
    oled.setTextSize(2);
    oled.setCursor(0, 8);

    char text[16] = {};
    snprintf(text, sizeof(text), "%u", value);
    oled.print(text);

    oled.OLEDupdate();
}
