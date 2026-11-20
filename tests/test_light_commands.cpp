// Reviewer tool for the output device (IO-1.3).
//
// Sends a fixed sequence of commands to a running output_device and prints
// what it does, so a reviewer can match each send against the device log
// and the physical LED:
//
//   1. value=1  -> light ON
//   2. value=0  -> light OFF
//   3. value=5  -> unknown value, device must log it and keep listening
//   4. garbage  -> malformed datagram, device must silently ignore it
//
// Usage:  test_light_commands <pi-ip> <device-id>
// The device ID is hardware-derived per Pi; get it from the output_device
// startup log (e.g. LGHT-6Hyw1jrugZ).

#include <arpa/inet.h>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

#include "device_config.h"

static bool sendMessage(int socketFd, const std::string &deviceId,
                        uint32_t value, const sockaddr_in &target)
{
    constexpr std::size_t ID_FIELD_SIZE = 16;   // 15 characters + '\0'
    constexpr std::size_t VALUE_FIELD_SIZE = 4; // uint32_t, network byte order

    if (deviceId.size() > 15)
    {
        std::cerr << "Device ID is too long (max 15 characters)" << std::endl;
        return false;
    }

    unsigned char message[ID_FIELD_SIZE + VALUE_FIELD_SIZE] = {};
    std::memcpy(message, deviceId.c_str(), deviceId.size());

    uint32_t networkValue = htonl(value);
    std::memcpy(message + ID_FIELD_SIZE, &networkValue, VALUE_FIELD_SIZE);

    ssize_t sent = sendto(socketFd, message, sizeof(message), 0,
                          reinterpret_cast<const sockaddr *>(&target), sizeof(target));
    return sent == static_cast<ssize_t>(sizeof(message));
}

static void sleepSeconds(int seconds)
{
    sleep(seconds);
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        std::cerr << "Usage: test_light_commands <pi-ip> <device-id>" << std::endl
                  << "Get the device ID from the output_device startup log." << std::endl;
        return 1;
    }

    const std::string targetIp = argv[1];
    const std::string deviceId = argv[2];

    int socketFd = socket(AF_INET, SOCK_DGRAM, 0);
    if (socketFd < 0)
    {
        perror("socket");
        return 1;
    }

    sockaddr_in target{};
    target.sin_family = AF_INET;
    target.sin_port = htons(config::OUTPUT_UDP_PORT);
    if (inet_pton(AF_INET, targetIp.c_str(), &target.sin_addr) != 1)
    {
        std::cerr << "Invalid IP: " << targetIp << std::endl;
        close(socketFd);
        return 1;
    }

    std::cout << "Sending commands to " << targetIp << ":" << config::OUTPUT_UDP_PORT
              << " for device " << deviceId << std::endl;
    std::cout << "Watch the LED and the output_device log on the Pi." << std::endl;

    // 1: light ON
    std::cout << "\n[1/4] value=1 -> expected: light ON" << std::endl;
    if (!sendMessage(socketFd, deviceId, 1, target))
    {
        std::cerr << "Send failed" << std::endl;
        close(socketFd);
        return 1;
    }
    sleepSeconds(2);

    // 2: light OFF
    std::cout << "[2/4] value=0 -> expected: light OFF" << std::endl;
    sendMessage(socketFd, deviceId, 0, target);
    sleepSeconds(2);

    // 3: unknown value, must be logged and ignored
    std::cout << "[3/4] value=5 -> expected: 'Unknown value: 5' in the log, light unchanged" << std::endl;
    sendMessage(socketFd, deviceId, 5, target);
    sleepSeconds(2);

    // 4: malformed datagram, must be silently ignored
    std::cout << "[4/4] 10 bytes of garbage -> expected: no reaction at all" << std::endl;
    sendto(socketFd, "garbagegarbage", 14, 0,
           reinterpret_cast<const sockaddr *>(&target), sizeof(target));
    sleepSeconds(1);

    std::cout << "\nDone. All four steps should match the output_device log." << std::endl;
    close(socketFd);
    return 0;
}
