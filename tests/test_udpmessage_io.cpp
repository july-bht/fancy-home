// Manual test listener for device -> hub messages.
// Receives UDP datagrams on the hub port and prints them as readable
// strings instead of raw bytes:

#include <arpa/inet.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

// The hub port; kept identical to the hub's own listener (device_config.h HUB_UDP_PORT)
constexpr int LISTEN_PORT = 8008;

int main()
{
    const int socketFd = socket(AF_INET, SOCK_DGRAM, 0);
    if (socketFd < 0)
    {
        perror("socket");
        return 1;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(LISTEN_PORT);

    if (bind(socketFd, reinterpret_cast<const sockaddr *>(&address), sizeof(address)) < 0)
    {
        perror("bind");
        close(socketFd);
        return 1;
    }

    std::cout << "Listening for device messages on port " << LISTEN_PORT << std::endl;

    unsigned char buffer[1024];

    while (true)
    {
        const ssize_t size = recvfrom(socketFd, buffer, sizeof(buffer), 0, nullptr, nullptr);
        if (size < 0)
        {
            perror("recvfrom");
            close(socketFd);
            return 1;
        }

        // Standard 20-byte message: 16-byte deviceId + 4-byte value (big-endian)
        if (size == 20)
        {
            std::string deviceId(reinterpret_cast<const char *>(buffer), 16);
            const size_t nullPos = deviceId.find('\0');
            if (nullPos != std::string::npos)
            {
                deviceId.resize(nullPos);
            }

            uint32_t networkValue = 0;
            std::memcpy(&networkValue, buffer + 16, 4);
            const uint32_t value = ntohl(networkValue);

            std::cout << deviceId << " value=" << value << std::endl;
        }
        else
        {
            // Not a standard message - show the raw bytes so nothing is hidden
            std::cout << "Unknown datagram (" << size << " bytes):";
            for (ssize_t i = 0; i < size; ++i)
            {
                std::cout << ' ' << std::hex << static_cast<unsigned int>(buffer[i]);
            }
            std::cout << std::dec << std::endl;
        }
    }
}
