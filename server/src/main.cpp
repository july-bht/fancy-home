#include <iostream>
#include "../inc/tcp_server.h"
#include "../../config/server_config.h"
#include <unistd.h>     // close
#include "../../config/web_server_config.h"
#include "../inc/api/http_api.h"
#include "../inc/tcp_server.h"

int main() {
    std::cout << "Starting" << std::endl;

    // Do not die when sending to a client that has disappeared
    std::signal(SIGPIPE, SIG_IGN);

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