#ifndef DEVICE_CONFIG_H
#define DEVICE_CONFIG_H

namespace config
{
    // GPIO (BCM numbering)
    constexpr const char *GPIO_CHIP = "/dev/gpiochip0";
    constexpr unsigned int BUTTON_PIN = 6; // Right button
    constexpr unsigned int LIGHT_PIN = 26; // Physical pin 37

    // Network
    constexpr const char *HUB_IP = "10.42.0.1"; // Can be overridden with the first program argument
    constexpr int HUB_UDP_PORT = 8008;          // The hub listens for device messages here
    constexpr int OUTPUT_UDP_PORT = 4601;       // The output device listens for commands here
}

#endif
