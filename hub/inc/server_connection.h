#ifndef SERVER_CONNECTION_H
#define SERVER_CONNECTION_H
#include <iostream>
#include <cstdint>
#include <string>


class serverConnection {
    private:

    public:
        //Constructor
        serverConnection();

        // Function to listen for incoming messages from the server and handle them accordingly
        void listen(/*const Message& msg*/);
};


#endif