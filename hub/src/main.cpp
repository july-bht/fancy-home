#include <iostream>
#include "../../interfaces/net/inc/message.h"
#include <sys/types.h> 
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <netdb.h>
#include <strings.h>

int main() {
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

    const char* text = "Hello World! This is the hub speaking, I want to talk with your manager!";
    sendMessage(hubSocket, text);

    std::cout << "Message sent!" << "\n";

    close(hubSocket);

    return 0;
}