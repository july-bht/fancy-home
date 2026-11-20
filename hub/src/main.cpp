#include "../inc/server_connection.h"
#include "../inc/preferences.h"
#include "../inc/device_registry.h"
#include <iostream>


int main() {
    std::cout << "Starting" << std::endl;  
    device_registry registry{};
    serverConnection sC{registry};

    // Connect to the server and start listening for messages
    sC.connectToServer();
    
    return 0;
}