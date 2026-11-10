#ifndef DEVICE_CONFIG_H
#define DEVICE_CONFIG_H

namespace config
{
    // GPIO (BCM-nummerering)
    constexpr const char *GPIO_CHIP = "/dev/gpiochip0";
    constexpr unsigned int BUTTON_PIN = 17; // Fysisk ben 11, knap til GND
    constexpr unsigned int LIGHT_PIN = 27;  // Fysisk ben 13

    // Netværk
    constexpr const char *HUB_IP = "127.0.0.1"; // Kan overskrives med første programargument
    constexpr int HUB_UDP_PORT = 8008;          // Hubben lytter efter enhedsbeskeder her
    constexpr int OUTPUT_UDP_PORT = 4601;       // Outputenheden lytter efter kommandoer her

    // Beskeder (midlertidigt, indtil ENH-grænsefladen er færdig)
    constexpr const char *MSG_BUTTON_PRESSED = "BUTTON_PRESSED";
    constexpr const char *MSG_LIGHT_ON = "LIGHT_ON";
    constexpr const char *MSG_LIGHT_OFF = "LIGHT_OFF";
}

#endif
