#include <csignal>      // std::signal, SIGPIPE
#include <iostream>
#include <thread>       // std::thread for the HTTP server
#include <unistd.h>     // close

#include "../../config/server_config.h"
#include "../../config/web_server_config.h"

#include "../inc/tcp_server.h"
#include "../inc/api/http_api.h"

int main() {
    std::cout << "Starting" << std::endl;

    // Do not die when sending to a client that has disappeared
    std::signal(SIGPIPE, SIG_IGN);

        // API-2: the web page and the API on port 8080, in its own thread.
    // runHttpServer() never returns, so it cannot run in main's thread together with the hub loop.
    std::thread httpThread(runHttpServer, config::HTTP_PORT);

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

    httpThread.join(); // Wait for the HTTP server thread to finish (it won't, but it's good practice)
    return 0;
}