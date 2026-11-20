#include "../inc/server_connection.h"
#include "../../interfaces/net/inc/message.h"
#include <iostream>
#include <fstream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <cstring>
#include <cinttypes>
#include <utility>

serverConnection::serverConnection(device_registry& registry) : registry_(registry) {
    server = gethostbyname("100.88.31.94"); // MC's IP RPi
}

serverConnection::~serverConnection() {
    close(sockfd);
    if (listenThread.joinable()) { // check Hvis thread er aktiv
        listenThread.join();
    }
}

// Listens for incoming messages from the server and handles them accordingly

void serverConnection::connectToServer() {
    printf("Starting hub...\n");  
    
    // Create a socket point
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        printf("ERROR opening socket");

    printf("Connecting to server...\n\n");
    
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    
    bcopy((char *)server->h_addr_list[0], (char *)&serv_addr.sin_addr.s_addr, server->h_length);
    
    serv_addr.sin_port = htons(config::HUB_PORT);
    if (connect(sockfd,(struct sockaddr *) &serv_addr,sizeof(serv_addr)) < 0) 
        printf("ERROR connecting");      

    // Start listening for messages in a separate thread
    listenThread = std::thread(&serverConnection::listen, this);
}

void serverConnection::listen() {

    int n;
    socklen_t len = sizeof(serv_addr);
     

    printf("Listening for messages...\n\n");
    while(true) {
        uint8_t headerBuffer[BUFSIZE];
        std::vector<char> payload;
        MessageHeader header = {};
        //int n = recvfrom(sockfd, buffer, BUFSIZE, MSG_WAITALL,
         //            (struct sockaddr *)&serv_addr, &len); 

        receiveHeader(sockfd, header);
        if (!isHeaderValid(header)) {
            printf("Invalid header received. Payload size: %u\n", header.payload_size);
            continue; // Skip processing this message
        }
        receivePayload(sockfd, header, payload);

        try {
            if (header.command == CommandType::INPUT_PREFERENCES) {
                InputPreference inputPref = parseInputPreference(header, payload);
                for (auto& outputDev : inputPref.devices) {
                    registry_.getInputDeviceById(inputPref.deviceID)->addPref(outputDev);
                }
            } else if (header.command == CommandType::OUTPUT_PREFERENCES) {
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

device_registry serverConnection::getRegistry() {
    return registry_;
}

// Validates the received message header
bool serverConnection::isHeaderValid(const MessageHeader& header) {
    return (header.payload_size <= BUFSIZE);
}

// Function to parse InputPreference from the received message
InputPreference serverConnection::parseInputPreference(const MessageHeader &header, const std::vector<char> &payload) {
    if (header.command != CommandType::INPUT_PREFERENCES) {
        throw std::invalid_argument("Invalid command type for InputPreference");
    }

    // Check if the payload size is sufficient for InputPreference
    if (payload.size() < sizeof(InputPreferencesPayload)) {
        std::cout << payload.size() << "\n" << sizeof(InputPreference) << "\n";
        throw std::runtime_error("Payload size is smaller than expected for InputPreference");
    }
    // Create an InputPreference object and copy the data from the payload
   
    InputPreferencesPayload inputPref;
    std::memcpy(&inputPref, payload.data(), sizeof(InputPreferencesPayload));

    // Validate the device ID
    std::size_t length = strnlen(inputPref.device_id, sizeof(inputPref.device_id));
    if (length == 0 || length == sizeof(inputPref.device_id)) { // Check if the device ID is null-terminated or empty
        throw std::runtime_error("Device ID is not null-terminated or empty");
    }
    

    return InputPreference{header.command, inputPref.device_id, {inputPref.devices[0], inputPref.devices[1]} /*inputPref.devices*/};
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