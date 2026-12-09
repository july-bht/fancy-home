#ifndef SERVER_CONNECTION_H
#define SERVER_CONNECTION_H
#include <netdb.h> 
#include <netinet/in.h>
#include <thread>
#include "device_registry.h"
#include "../../interfaces/net/inc/message.h"
#include "../../config.h"
#include <atomic>
#include <mutex>
#include <iostream>
#include <condition_variable>
#include <string>

// The buffer size for receiving messages from the server
constexpr int BUFSIZE = 1000;

// The server connection class handles the connection to the server, including sending and receiving messages, and managing the device registry.
struct InputPreference {
    CommandType header;
    std::string deviceID;
    std::vector<std::string> output_devices_ids;

    
    // Constructor to initialize the InputPreference struct with a command type, device ID, and a vector of output device IDs
    InputPreference(CommandType header_, std::string deviceID_, std::vector<std::string> devices);
    
   
};

// The OutputPreference struct represents the output preferences for a device, including the command type, device ID, activation time, and value.
struct OutputPreference {
    CommandType header;
    std::string deviceID;
    uint32_t activationTime;
    double value;
};

// The serverConnection class manages the connection to the server, including sending and receiving messages, and managing the device registry.
class serverConnection {

    public:
        //Constructor
        serverConnection(device_registry& registry, const std::string& serverAddress);
        ~serverConnection();

        device_registry& getRegistry();

        // Connects to the server using the specified host and port from the config.h file
        void connectToServer();
        void listen();
        void manageRespond();
        bool getRunning();
        void eventToServer(const std::string& deviceId, uint8_t action, bool isInput);

        // Temperature
        void sensorToServer(const std::string& deviceId, int32_t hundredths);
        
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
        //bool turn{false};
        std::atomic<bool> running{true};
        std::condition_variable cv;
        std::mutex mut;

        // Flag to indicate if the send thread is ready to send messages
        std::atomic<bool> connected_{false};
        std::mutex sendMutex;
};

#endif