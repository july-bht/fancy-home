#include <iostream>
#include "udp_listener.h"

int main()
{
    // Start the udp thread.
    UdpListener listener;
    if (!listener.start())
    {
        std::cerr << "Failed to start UDP listener\n";
        return 1;
    }
    std::cout << "UDP listener started. Press Enter to stop...\n";
    std::cin.get();
    listener.stop();
    std::cout << "UDP listener stopped.\n";
    return 0;
}