#ifndef SERVER_CONNECTION_H
#define SERVER_CONNECTION_H
#include <netdb.h> 
#include <netinet/in.h>
#include <thread>
#include "device_registry.h"
#include "../../interfaces/net/inc/message.h"
#include "../../config/server_config.h"
constexpr int BUFSIZE = 1000;

struct InputPreference {
    CommandType header;
    std::string deviceID;
    output_device devices[16];

    
};

struct OutputPreference {
    CommandType header;
    std::string deviceID;
    uint32_t activationTime;
    double value;
};

class serverConnection {

    public:
        //Constructor
        serverConnection(device_registry& registry);
        ~serverConnection();

        // Function to listen for incoming messages from the server and handle them accordingly
        void connectToServer();
        void listen( /*const Message& msg*/);
    private:
        device_registry& registry_;
        int sockfd;
        struct sockaddr_in serv_addr;
        struct hostent *server;
        std::thread listenThread;
        bool isHeaderValid(const MessageHeader& header);
        InputPreference parseInputPreference(const MessageHeader &header, const std::vector<char> &payload);
        OutputPreference parseOutputPreference(const MessageHeader &header, const std::vector<char> &payload);
        // std::thread sendThread;
};

#endif