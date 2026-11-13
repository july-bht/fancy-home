#include "display_device.h"
#include "device_config.h"
#include <cstdint>
#include <iostream>
#include <stdexcept>

static constexpr uint32_t DISPLAY_CLEAR_VALUE = 0xFFFFFFFF;

DisplayDevice::DisplayDevice(const std::string &hubIp, int hubPort)
    : OutputDevice(hubIp, hubPort, "DISP", config::OUTPUT_UDP_PORT),
      display()
{
    if (!display.isOpen())
    {
        throw std::runtime_error("Failed to initialize OLED display");
    }
}

void DisplayDevice::run()
{
    std::cout << "Display device " << deviceId << " listening on port "
              << config::OUTPUT_UDP_PORT << std::endl;

    while (true)
    {
        uint32_t value = 0;
        if (!receiveFromHub(value))
        {
            throw std::runtime_error("Failed to receive from hub");
        }

        if (value == DISPLAY_CLEAR_VALUE)
        {
            display.clear();
            std::cout << "Display cleared" << std::endl;
        }
        else
        {
            // The display shows the value exactly as received - what the
            // number means is decided by the hub (see interfaces/enh/README.md)
            display.showValue(value);
            std::cout << "Displayed " << value << std::endl;
        }
    }
}
