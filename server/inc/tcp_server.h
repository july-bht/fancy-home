// lytter efter hubs
#include <vector>

#ifndef TCP_SERVER_H
#define TCP_SERVER_H


class TcpServer {

private:
  // Server port and socket
  const int port;
  int serverSocket = -1;

  struct HubConnection {
    int socket;
    std::string hubID;
  };

public:
  // Constructor and destructor
  TcpServer(const int port);
  ~TcpServer();

  // Start the server
  bool start();

  // Accept a connection from a hub
  int acceptHub();

  std::vector<HubConnection> connectedHubs; // Store the connected hubs 
};
#endif