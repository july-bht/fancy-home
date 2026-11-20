#include "button_device.h"
#include "device_config.h"
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <cstdint>

static constexpr uint32_t BUTTON_PRESSED_VALUE = 1;

static constexpr std::chrono::milliseconds POLL_INTERVAL(10);

ButtonDevice::ButtonDevice(const std::string &hubIp, int hubPort)
    : InputDevice(hubIp, hubPort, "BUTT"),
      button(config::GPIO_CHIP, config::BUTTON_PIN)
{
    if (!button.isOpen())
    {
        throw std::runtime_error("Failed to open GPIO pin " + std::to_string(config::BUTTON_PIN));
    }
}

void ButtonDevice::run()
{
    std::cout << "Sending button presses to the hub" << std::endl;

    while (true)
    {
        int result = button.pollPress();
        if (result < 0)
        {
            throw std::runtime_error("Failed to read button");
        }

        if (result > 0 && sendToHub(BUTTON_PRESSED_VALUE))
        {
            std::cout << "Button pressed, sent value " << BUTTON_PRESSED_VALUE << std::endl;
        }

        std::this_thread::sleep_for(POLL_INTERVAL);
    }
}