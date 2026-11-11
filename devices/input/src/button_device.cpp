#include "button_device.h"
#include "device_config.h"
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <thread>

static constexpr std::chrono::milliseconds POLL_INTERVAL(10);

ButtonDevice::ButtonDevice(const std::string &hubIp, int hubPort)
    : InputDevice(hubIp, hubPort, "BTN"),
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

        if (result > 0 && sendToHub(config::MSG_BUTTON_PRESSED))
        {
            std::cout << "Button pressed, sent " << config::MSG_BUTTON_PRESSED << std::endl;
        }

        std::this_thread::sleep_for(POLL_INTERVAL);
    }
}