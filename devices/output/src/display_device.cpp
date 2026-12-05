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
    announceToHub();

    std::cout << "Display device " << deviceId << " listening on port "
              << config::OUTPUT_UDP_PORT << std::endl;

    // Heartbeat window: if the hub is silent this long it may have
    // restarted, so the device re-announces itself
    setReceiveTimeout(30);

    while (true)
    {
        uint32_t value = 0;
        if (!receiveFromHub(value))
        {
            // No command arrived within the window (or the hub went away):
            // say hello again so a restarted hub learns this device
            announceToHub();
            continue;
        }

        if (value == ACK_VALUE)
        {
            continue; // late hello acknowledgment
        }
        if (value == DISPLAY_CLEAR_VALUE)
        {
            display.clear();
            std::cout << "Display cleared" << std::endl;
        }
        else
        {
            // Button events always carry the value 1 (see the wire format):
            // each one counts the local counter up. Every other value is a
            // measurement in centi-degrees and is shown as degrees C.
            if (value == 1)
            {
                pressCount++;
                display.showValue(pressCount);
            }
            else
            {
                display.showDegrees(static_cast<int32_t>(value));
            }
        }
    }
}
