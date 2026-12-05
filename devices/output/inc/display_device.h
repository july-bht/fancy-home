#ifndef DISPLAY_DEVICE_H
#define DISPLAY_DEVICE_H

#include <string>

#include "output_device.h"
#include "display.h"

// Output device that shows values from the hub on the OLED.
// 0xFFFFFFFF clears the screen, other values are shown on the screen.
class DisplayDevice : public OutputDevice
{
public:
    DisplayDevice(const std::string &hubIp, int hubPort);

    void run() override;

private:
    Display display;
    uint32_t pressCount = 0; // counts button events received from the hub
};

#endif // DISPLAY_DEVICE_H
