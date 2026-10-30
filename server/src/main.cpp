#include <iostream>
#include "../inc/tcp_server.h"
#include "../../config/server_config.h"
#include <unistd.h>     // close

// Should be moved to net/
void readTextTCP(int inSocket, char *text, int maxLength) {
  char ch = 0;
  int pos = 0;

  read(inSocket, &ch, 1);

  while (ch != 0) {
    if (pos < maxLength)
      text[pos++] = ch;
    read(inSocket, &ch, 1);
  }
  text[pos] = 0; // insert null termination
}

int main() {
    std::cout << "Starting" << std::endl;

    //TcpServer server = TcpServer(SERVER_PORT);
    TcpServer server(config::SERVER_PORT);

    // Start the server
    if (!server.start()) {
        std::cerr << "Failed to start server" << std::endl;
        return 1;
    }
    std::cout << "Server started successfully" << std::endl;

    // Accept connections from hubs in a loop
    while (true){
        // Accept a connection from a hub
        int hubSocket = server.acceptHub();

        // Error handling for acceptHub
        if (hubSocket < 0) {
            std::cerr << "Failed to accept hub connection" << std::endl;
            continue;
        }

        close(hubSocket);
    }
    return 0;
}