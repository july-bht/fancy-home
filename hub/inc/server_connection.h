#ifndef SERVER_CONNECTION_H
#define SERVER_CONNECTION_H
#include <netdb.h> 
#include <netinet/in.h>
#include <thread>
#include "device_registry.h"
#include "../../interfaces/net/inc/message.h"
#include "../../config/server_config.h"
constexpr int BUFSIZE = 1000;

class serverConnection {

    public:
        //Constructor
        serverConnection();
        ~serverConnection();

        // Function to listen for incoming messages from the server and handle them accordingly
        void connectToServer();
        void listen(device_registry registry /*const Message& msg*/);
    private:
        int sockfd;
        struct sockaddr_in serv_addr;
        struct hostent *server;
        std::thread listenThread;
        // std::thread sendThread;
};

#endif