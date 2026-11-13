#pragma once

#include <string>

#include "output_device.h"
#include "display.h"

// Output device that shows values from the hub on the OLED.
// Value semantics (see interfaces/enh/README.md):
//   0xFFFFFFFF -> clear the screen
class DisplayDevice : public OutputDevice
{
public:
    DisplayDevice(const std::string &hubIp, int hubPort);

    void run() override;

private:
    Display display;
};

#endif
