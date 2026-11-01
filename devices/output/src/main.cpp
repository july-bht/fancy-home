// Output device: waits for commands from the hub over UDP
// and turns the light on or off.
// Run: ./output_device

#include <iostream>
#include <string>
#include <arpa/inet.h>   // htons
#include <sys/socket.h>  // socket, bind, recvfrom
#include <unistd.h>      // close
#include "light.h"
#include "device_config.h"

int main() {
    std::cout << "Starting" << std::endl;

    // Open the light
    Light light(config::GPIO_CHIP, config::LIGHT_PIN);
    if (!light.isOpen()) {
        std::cerr << "Failed to open GPIO pin " << config::LIGHT_PIN << std::endl;
        return 1;
    }

    // Create a UDP socket
    int udpSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udpSocket < 0) {
        std::cerr << "Failed to create UDP socket" << std::endl;
        return 1;
    }

    // Listen on our port, on all network interfaces
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(config::OUTPUT_UDP_PORT);
    if (bind(udpSocket, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0) {
        std::cerr << "Failed to bind UDP port " << config::OUTPUT_UDP_PORT << std::endl;
        close(udpSocket);
        return 1;
    }

    std::cout << "Listening for commands on port " << config::OUTPUT_UDP_PORT << std::endl;

    char buffer[256];
    while (true) {
        // Wait for a message
        ssize_t received = recvfrom(udpSocket, buffer, sizeof(buffer) - 1, 0, nullptr, nullptr);
        if (received < 0) {
            std::cerr << "Failed to receive message" << std::endl;
            continue;
        }

        // Turn the bytes into a string
        std::string command(buffer, received);

        // Remove newline at the end (netcat adds one when testing by hand)
        while (!command.empty() && (command.back() == '\n' || command.back() == '\r')) {
            command.pop_back();
        }

        // Do what the command says
        if (command == config::MSG_LIGHT_ON) {
            light.turnOn();
            std::cout << "Light on" << std::endl;
        } else if (command == config::MSG_LIGHT_OFF) {
            light.turnOff();
            std::cout << "Light off" << std::endl;
        } else {
            std::cerr << "Unknown command: " << command << std::endl;
        }
    }
}
