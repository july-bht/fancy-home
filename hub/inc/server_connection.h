#ifndef SERVER_CONNECTION_H
#define SERVER_CONNECTION_H
#include "../../interfaces/net/inc/message.h"
#include "../../config/server_config.h"
class serverConnection {
    private:

    public:
        //Constructor
        serverConnection();

        // Function to listen for incoming messages from the server and handle them accordingly
        void listen(/*const Message& msg*/);
};

#endif