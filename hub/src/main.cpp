#include <iostream>
#include "../../interfaces/net/inc/message.h"
#include <sys/types.h> 
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(4400);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));

    const char* text = "Hello World! This is the client speaking, I want to talk with your manager!";
    sendMessage(clientSocket, message);

    close(clientSocket);


    return 0;
}