#include <iostream>
#include <string>
#include <cstring>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include "button.h"
#include "device_config.h"

int main(int argc, char *argv[])
{
    std::cout << "Starting" << std::endl;

    // Hubbens IP kan gives som første argument
    std::string hubIp = (argc > 1) ? argv[1] : config::HUB_IP;

    Button button(config::GPIO_CHIP, config::BUTTON_PIN);
    if (!button.isOpen())
    {
        std::cerr << "Failed to open GPIO pin " << config::BUTTON_PIN << std::endl;
        return 1;
    }

    int udpSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udpSocket < 0)
    {
        std::cerr << "Failed to create UDP socket" << std::endl;
        return 1;
    }

    sockaddr_in hubAddress{};
    hubAddress.sin_family = AF_INET;
    hubAddress.sin_port = htons(config::HUB_UDP_PORT);
    if (inet_pton(AF_INET, hubIp.c_str(), &hubAddress.sin_addr) != 1)
    {
        std::cerr << "Invalid hub IP: " << hubIp << std::endl;
        close(udpSocket);
        return 1;
    }

    std::cout << "Sending button presses to " << hubIp << ":" << config::HUB_UDP_PORT << std::endl;

    // Send én UDP-besked for hvert tryk på knappen
    while (button.waitForPress())
    {
        const char *message = config::MSG_BUTTON_PRESSED;
        ssize_t sent = sendto(udpSocket, message, std::strlen(message), 0,
                              reinterpret_cast<sockaddr *>(&hubAddress), sizeof(hubAddress));
        if (sent < 0)
        {
            std::cerr << "Failed to send message" << std::endl;
        }
        else
        {
            std::cout << "Button pressed, sent " << message << std::endl;
        }
    }

    std::cerr << "Failed to read button" << std::endl;
    close(udpSocket);
    return 1;
}
