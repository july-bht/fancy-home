#include "../inc/tcp_server.h"

#include <arpa/inet.h>  // inet_ntop, htons
#include <netinet/in.h> // sockaddr_in
#include <sys/socket.h> // socket, bind, listen, accept
#include <unistd.h>     // close

#include <cstdio> // perror
#include <iostream>

// Constructor
TcpServer::TcpServer(const int port) : port(port) {}

// Destructor
TcpServer::~TcpServer() {
  if (serverSocket >= 0) {
    close(serverSocket);
  }
}

// Start the server
bool TcpServer::start() {
  // Create a socket
  serverSocket = socket(AF_INET, SOCK_STREAM, 0);
  // Error handling for socket creation
  if (serverSocket < 0) {
    perror("socket");
    return false;
  }

  // Init server address
  sockaddr_in address{};
  address.sin_family = AF_INET; // IPv4
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(port);

  // Binds socket to server address
  if (bind(serverSocket, (const sockaddr *)&address, sizeof(address)) < 0) {
    perror("bind");
    return false;
  }

  // Start listening for incoming connections
  if (listen(serverSocket, 5) < 0) {
    perror("listen");
    return false;
  }

  std::cout << "Server started to listen on port " << port << std::endl;

  return true;
}

int TcpServer::acceptHub() {

  sockaddr_in hubAddress{};
  socklen_t length = sizeof(hubAddress);

  // Accept a new connection
  int hubSocket = accept(serverSocket, (struct sockaddr *)&hubAddress, &length);
  // Error handling for accept
  if (hubSocket < 0) {
    perror("accept");
    return -1;
  }
  char hubIP[INET_ADDRSTRLEN];
  inet_ntop(AF_INET, &(hubAddress.sin_addr), hubIP, INET_ADDRSTRLEN);
  std::cout << "Accepted connection from hub: " << hubIP << ":"
            << ntohs(hubAddress.sin_port) << std::endl;

  return hubSocket;
}
