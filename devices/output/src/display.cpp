#include "display.h"

Display::Display() : oled(128, 32, i2cDriver)
{
    if (!i2cDriver.isOpen())
    {
        return; // isOpen() will report false
    }

    // Sets the display buffer and turns the OLED on
    if (!oled.OLEDSetBufferPtr(128, 32, screenBuffer, sizeof(screenBuffer)))
    {
        return;
    }
    oled.OLEDbegin(0x3c);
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

void Display::showDegrees(int32_t centiDegrees)
{
    oled.OLEDclearBuffer();
    oled.setTextColor(WHITE);
    oled.setTextSize(2);
    oled.setCursor(0, 8);

    // Splits centi-degrees into whole degrees and hundredths, keeping the sign
    const bool negative = centiDegrees < 0;
    const uint32_t magnitude = negative ? -static_cast<uint32_t>(centiDegrees) : static_cast<uint32_t>(centiDegrees);

    char text[16] = {};
    snprintf(text, sizeof(text), "%s%u.%02u C", negative ? "-" : "", magnitude / 100, magnitude % 100);
    oled.print(text);

    oled.OLEDupdate();
}
