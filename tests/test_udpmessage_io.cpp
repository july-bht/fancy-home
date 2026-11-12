#include <cstdio>
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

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
    address.sin_port = htons(8008);

    if (bind(socketFd, reinterpret_cast<const sockaddr *>(&address), sizeof(address)) < 0)
    {
        perror("bind");
        close(socketFd);
        return 1;
    }

    unsigned char message[1024];

    while (true)
    {
        const ssize_t size = recvfrom(socketFd, message, sizeof(message), 0, nullptr, nullptr);
        if (size < 0)
        {
            perror("recvfrom");
            close(socketFd);
            return 1;
        }

        std::cout << "Received " << size << " bytes:";
        for (ssize_t i = 0; i < size; ++i)
        {
            std::cout << ' ' << std::hex
                      << static_cast<unsigned int>(message[i]);
        }
        std::cout << std::dec << '\n';
    }
}
