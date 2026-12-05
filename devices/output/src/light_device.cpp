#include "light_device.h"
#include "device_config.h"
#include <cstdint>
#include <iostream>
#include <stdexcept>

static constexpr uint32_t LIGHT_ON_VALUE = 1;
static constexpr uint32_t LIGHT_OFF_VALUE = 0;

LightDevice::LightDevice(const std::string &hubIp, int hubPort)
    : OutputDevice(hubIp, hubPort, "LGHT", config::OUTPUT_UDP_PORT),
      light(config::GPIO_CHIP, config::LIGHT_PIN)
{
    if (!light.isOpen())
    {
        throw std::runtime_error("Failed to open GPIO pin " + std::to_string(config::LIGHT_PIN));
    }
}

void LightDevice::run()
{
    // Register the light device with the hub
    announceToHub();

    std::cout << "Light device " << deviceId << " listening on port "
              << config::OUTPUT_UDP_PORT << std::endl;

    // Set the timeout for receiving new announcements
    // If the hub is silent for this long, it may have been restarted, so the device re-announces itself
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

        if (value != LIGHT_ON_VALUE && value != LIGHT_OFF_VALUE)
        {
            std::cerr << "Unknown value: " << value << std::endl;
            continue;
        }

        bool ok = (value == LIGHT_ON_VALUE) ? light.turnOn() : light.turnOff();
        if (!ok)
        {
            throw std::runtime_error("Failed to write GPIO pin");
        }
        std::cout << "Light " << (value == LIGHT_ON_VALUE ? "on" : "off") << std::endl;
    }
}