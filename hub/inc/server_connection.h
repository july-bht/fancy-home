#ifndef SERVER_CONNECTION_H
#define SERVER_CONNECTION_H
#include <netdb.h> 
#include <netinet/in.h>
#include <thread>
#include "device_registry.h"
#include "../../interfaces/net/inc/message.h"
#include "../../config/server_config.h"
#include <atomic>
#include <mutex>
#include <condition_variable>
constexpr int BUFSIZE = 1000;

struct InputPreference {
    CommandType header;
    std::string deviceID;
    std::vector<std::string> output_devices_ids;

    //InputPreference() {};
    
    InputPreference(CommandType header_, std::string deviceID_, std::vector<std::string> devices) {
        header = header_;
        std::cout << "copy header success \n";
        deviceID = deviceID_;
        std::cout << "copy id success \n";

        for(auto& test :  devices) {
            output_devices_ids.push_back(test);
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

        // Function to listen for incoming messoutput_device_ids[16]ages from the server and handle them accordingly
        void connectToServer();
        void listen( /*const Message& msg*/);
        void manageRespond();
        //husk at gøre dem private efter test
        InputPreference parseInputPreference(const MessageHeader &header, std::vector<char> &payload);
        OutputPreference parseOutputPreference(const MessageHeader &header, const std::vector<char> &payload);
    private:
        device_registry& registry_;
        int sockfd = -1;
        struct sockaddr_in serv_addr{};
        struct hostent *server = nullptr;
        std::thread listenThread;
        bool isHeaderValid(const MessageHeader& header);
        std::thread sendThread;
        bool turn{false};
        std::condition_variable cv;
        std::mutex mut;
};

#endif