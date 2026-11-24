#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include "../hub/inc/udp_listener.h"
#include "../hub/inc/device.h"
#include "../hub/inc/device_registry.h"
#include<iostream>
#include <cstring>
// compile kommand
// g++ hub/src/device.cpp hub/src/device_registry.cpp hub/src/udp_listener.cpp tests/test_udplistener.cpp -o test_udplistener

constexpr int PORT = 8008;
constexpr char deviceID[] = "LGHT-1234567890";

int main() {

    device_registry registry{};
    UdpListener udp{registry};
    if (!udp.start())
    {
        std::cerr << "Failed to start UdpListener" << std::endl;
        return -1;
    }

    int socketFD = socket(AF_INET, SOCK_DGRAM, 0);
    if (socketFD < 0) {
        perror("socket creation failed");
        return -1;
    }
    
    unsigned char message[20];
    std::memcpy(message, deviceID, sizeof(deviceID)); // first 16 bytes for deviceID
    const uint32_t value = htonl(0);
    std::memcpy(message + 16, &value, sizeof(value)); // next 4 bytes for value
    

    sockaddr_in hub{};
    hub.sin_family = AF_INET;
    hub.sin_port = htons(PORT);
    hub.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    sendto(socketFD, message, sizeof(message), 0,
           reinterpret_cast<const sockaddr *>(&hub), sizeof(hub));
    

    ssize_t size = recvfrom(socketFD, message, sizeof(message), 0, nullptr, nullptr);
    if (size < 0) {
        perror("recvfrom failed");
        return -1;
    }

    std::cout << "recieved: " << size << "\n";
    
    return 0;
}