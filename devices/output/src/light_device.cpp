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

    while (true)
    {
        uint32_t value = 0;
        if (!receiveFromHub(value))
        {
            throw std::runtime_error("Failed to receive from hub");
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