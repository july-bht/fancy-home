#ifndef SERVER_CONNECTION_H
#define SERVER_CONNECTION_H
#include <netdb.h> 
#include <netinet/in.h>
#include <thread>
#include "device_registry.h"
#include "../../interfaces/net/inc/message.h"
#include "../../config/server_config.h"
#include <algorithm>
constexpr int BUFSIZE = 1000;

struct InputPreference {
    CommandType header;
    std::string deviceID;
    std::string output_device_ids[16];
    int count;

    InputPreference() {};

    InputPreference(CommandType header_, std::string deviceID_, std::string devices_[16], int devices) {
        header = header_;
        std::cout << "copy header success \n";
        deviceID = deviceID_;
        std::cout << "copy id success \n";
        count = devices;

        for (int i = 0; i < devices; i++) {
            output_device_ids[i] = devices_[i];
        }
        std::cout << "copy array success (InputPreference) \n";
    }
   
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

        device_registry getRegistry();

        // Function to listen for incoming messages from the server and handle them accordingly
        void connectToServer();
        void listen( /*const Message& msg*/);
        //husk at gøre dem private efter test
        InputPreference parseInputPreference(const MessageHeader &header, const std::vector<char> &payload);
        OutputPreference parseOutputPreference(const MessageHeader &header, const std::vector<char> &payload);
    private:
        device_registry& registry_;
        int sockfd;
        struct sockaddr_in serv_addr;
        struct hostent *server;
        std::thread listenThread;
        bool isHeaderValid(const MessageHeader& header);
        
        // std::thread sendThread;
};

#endif