#include "../inc/server_connection.h"
#include "../../interfaces/net/inc/message.h"
#include "../inc/device_registry.h"
#include <iostream>
#include <arpa/inet.h>
#include <fstream>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/socket.h>
#include <cstring>
#include <cinttypes>
#include <utility>
#include <chrono>
#include <typeinfo>

serverConnection::serverConnection(device_registry& registry) : registry_(registry) {
    server = gethostbyname("100.88.31.94"); // MC's IP RPi
    //server = gethostbyname("100.82.2.7");
}


serverConnection::~serverConnection() {
    std::cout << "DESTRUCTOR called, sockfd is closed \n";
    running = false;

    if(sockfd != -1) {
        close(sockfd);
        sockfd = -1;
    }
    if (listenThread.joinable()) { // check Hvis thread er aktiv
        listenThread.join();
    }
}

// Listens for incoming messages from the server and handles them accordingly

void serverConnection::manageRespond() {
      
}

bool serverConnection::getRunning() {
    return running;
}

void serverConnection::connectToServer() {
    printf("Starting hub...\n");  
    
    // Create a socket point    

    this->sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("ERROR opening socket");
    } else {
        printf("socket created SUCCESSFULLY\n");
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(config::SERVER_PORT); //hub og server skal være på samme port for at det virker
   
    std::memcpy(&serv_addr.sin_addr.s_addr, server->h_addr, server->h_length);
    // bcopy((char *)server->h_addr_list[0], (char *)&serv_addr.sin_addr.s_addr, server->h_length);
    
    printf("Connecting to server...\n");
    if (connect(this->sockfd,(struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("ERROR connecting");
        close(this->sockfd);
        return; 
    } else {
        printf("connection established SUCCESSFULLY\n");
    }
             

    // Start listening for messages in a separate thread
    //sendThread = std::thread(&serverConnection::manageRespond, this);
    listenThread = std::thread(&serverConnection::listen, this);

    listenThread.join();

}

void serverConnection::listen() {

    printf("Listening for messages...\n\n");

    while(running) {

        // std::cout << "inside while loop\n";
        MessageHeader header = {};
        std::vector<char> payload;
        bool headerIsReceived = false;

        // Check if socket is still valid
        if (sockfd < 0) {            
            std::cout << "Socket error \n";
            std::cout << "sockfd = " << sockfd << "\n";
            return;   
        }
        
        // headersize = 8
        headerIsReceived = receiveHeader(this->sockfd, header); // FEJL

        if (!isHeaderValid(header)) {
            printf("Invalid header received. Payload size: %u\n", header.payload_size);
            continue; // Skip processing this message
        }

        if (headerIsReceived) {
            payload.resize(header.payload_size);
            receivePayload(this->sockfd, header, payload);

            std::cout << "payload data: " << payload.data() << std::endl;

            try {
                if (header.command == CommandType::INPUT_PREFERENCES) {
                    std::cout << "header command == INPUT_PREFERENCES \n";
                    const InputPreference inputPref = parseInputPreference(header, payload);
  
                    for (const auto& id : inputPref.output_devices_ids) {
                        std::cout << "Output id received: " << id << "\n";
                        auto output_device_id = registry_.getOutputDeviceById(id);
                        registry_.getInputDeviceById(inputPref.deviceID)->addPref(*output_device_id);
                        std::cout << "size: " << registry_.getInputDeviceById(inputPref.deviceID)->getPref().output_devices.size() << "\n";
                    } 
                } else if (header.command == CommandType::OUTPUT_PREFERENCES) {
                    std::cout << "header command == OUTPUT_PREFERENCES \n";
                    OutputPreference outputPref = parseOutputPreference(header, payload);
                    registry_.getOutputDeviceById(outputPref.deviceID)->addPref(outputPref.activationTime, outputPref.value);
                } else {
                    printf("Unknown command type received: %d\n", header.command);
                }
            } catch (const std::exception& e) {
                printf("Error processing message: %s\n", e.what());
            }
        }
    }  
}

device_registry serverConnection::getRegistry() {
    return registry_;
}

// Validates the received message header
bool serverConnection::isHeaderValid(const MessageHeader& header) {
    return (header.payload_size <= BUFSIZE);
}

// Function to parse InputPreference from the received message
InputPreference serverConnection::parseInputPreference(const MessageHeader &header, std::vector<char> &payload) {
    if (header.command != CommandType::INPUT_PREFERENCES) {
        throw std::invalid_argument("Invalid command type for InputPreference");
    }

    // Check if the payload size is sufficient for InputPreference

    // === Jules outcommented =================
    // if (payload.size() > sizeof(InputPreferencesPayload)) {
    //     std::cout << "payload.size(): " << payload.size() << "\n";
    //     std::cout << "InputPreferencesPayload: " << sizeof(InputPreferencesPayload) << "\n";
    //     throw std::runtime_error("Payload size is too big");
    // }
    // ======================

    
    // Check if the payload size is valid for InputPreference
    constexpr size_t idSize = 16;
    if (payload.size() < idSize || (payload.size() - idSize) % idSize != 0) {
        throw std::runtime_error("Payload size is not valid for InputPreference");
    }


    // Create an InputPreference object and copy the data from the payload
       std::cout << "payload data: " << payload.data() << "\n";
    InputPreferencesPayload inputPref;

    //data gets corrputed because you cant use memcpy on std::string and vectors
    //std::memcpy(&inputPref, payload.data(), payload.size()); 
    std::memcpy(inputPref.device_id, payload.data(), idSize); // Copy the device ID from the payload
    for (std::size_t offset = idSize; offset + idSize <= payload.size(); offset += idSize){
        const char* outputId = payload.data() + offset; // Pointer to the current output device ID in the payload
        const std::size_t length = strnlen(outputId, idSize); // Get the length of the output device ID, ensuring it's null-terminated
        
        // Only add the output device ID if it's not empty
        if(length != 0){
            inputPref.output_device_ids.emplace_back(outputId, length); // Copy each output device ID from the payload
        }
    }
    

    std::cout << "device_id after memcpy: " << inputPref.device_id << "\n";
    std::cout << "payload data: " << payload.data() << "\n";
    std::cout << "payload size: " << payload.size() << "\n";
    std::cout << "inputPref size: " << sizeof(inputPref) << "\n";


    // Validate the device ID
    std::size_t length = strnlen(inputPref.device_id, sizeof(inputPref.device_id));
    if (length == 0 || length == sizeof(inputPref.device_id)) { // Check if the device ID is null-terminated or empty
        throw std::runtime_error("Device ID is not null-terminated or empty");
    }

    std::cout << "right before Input Prefrence construction \n";
    
    return {header.command, inputPref.device_id, inputPref.output_device_ids};
}

// Function to parse OutputPreference from the received message
OutputPreference serverConnection::parseOutputPreference(const MessageHeader &header, const std::vector<char> &payload) {
    // Check if the command type is correct
    if (header.command != CommandType::OUTPUT_PREFERENCES) {
        throw std::invalid_argument("Invalid command type for OutputPreference");
    }

    // Check if the payload size is sufficient for OutputPreference
    if (payload.size() < sizeof(OutputPreferencesPayload)) {
        throw std::runtime_error("Payload size is smaller than expected for OutputPreference");
    }

    // Create an OutputPreference object and copy the data from the payload
    OutputPreferencesPayload outputPref;
    std::memcpy(&outputPref, payload.data(), sizeof(OutputPreferencesPayload));


    // Validate the device ID
    std::size_t length = strnlen(outputPref.device_id, sizeof(outputPref.device_id));
    if (length == 0 || length == sizeof(outputPref.device_id)) { // Check if the device ID is null-terminated or empty
        throw std::runtime_error("Device ID is not null-terminated or empty");
    }

    // Validate value
    if (outputPref.value < 0.0 || outputPref.value > 1.0) {
        throw std::runtime_error("Value must be between 0.0 and 1.0");
    }

    // Return the OutputPreference object
    return OutputPreference{header.command, outputPref.device_id, outputPref.activation_time, outputPref.value};
}