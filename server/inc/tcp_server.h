// lytter efter hubs
#ifndef TCP_SERVER_H
#define TCP_SERVER_H

class TcpServer {

private:
  // Server port and socket
  const int port;
  int serverSocket = -1;

public:
  // Constructor and destructor
  TcpServer(const int port);
  ~TcpServer();

  // Start the server
  bool start();

  // Accept a connection from a hub
  int acceptHub();
};
#endif