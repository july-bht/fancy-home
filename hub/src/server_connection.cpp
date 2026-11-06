#include "../inc/server_connection.h"
#include "../../interfaces/net/inc/message.h"
#include <iostream>
#include <cstdint>

// standard values in constructor
serverConnection::PreferenceManager() : auto_turn_off(60), light_brightness(100) {};

// Getfunctions
void serverConnection::setPrefBuffer(preferencePayload pref) {
    prefBuffer = pref;
}
preferencePayload preferenceManager::getPrefBuffer() {
    return prefBuffer;
}

void serverConnection::listen(const Message& msg) {

    // brug en enkelt funktion fra grænsefladen senere 

    std::cout << "Starting hub..." << "\n";
    int hubSocket = socket(AF_INET, SOCK_STREAM, 0);
    // Finds host by argument 1
    char* IP = "10.183.185.215";
    hostent* host = gethostbyname(IP);
    if (host == NULL) {
        fprintf(stderr, "Host not found");
        exit(1);
    }

    // Sets client address using host
    sockaddr_in hub_addr;
    bzero((char*) &hub_addr, sizeof(hub_addr));
    hub_addr.sin_family = AF_INET;
    hub_addr.sin_port = htons(4400);
    bcopy(host->h_addr_list[0], &hub_addr.sin_addr.s_addr, host->h_length);

    connect(hubSocket, (struct sockaddr*)&hub_addr, sizeof(hub_addr));


    while(true) {
        Message msg;

        int bytesReceived = recv(hubSocket, &msg, sizeof(Message), 0);

        if (bytesReceived > 0) {
            // eksempel kode
            setPrefBuffer(msg);
        
            prefrenceReceived = true;
        } else {
            std::cerr << "Error: Received wrong payload" << "\n";
        }
    }
}
