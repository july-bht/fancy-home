#include "../inc/server_connection.h"
#include "../../interfaces/net/inc/message.h"
#include "../inc/device_registry.h"
#include <arpa/inet.h>
#include <chrono>
#include <cinttypes>
#include <cstring>
#include <fcntl.h>
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <typeinfo>
#include <unistd.h>
#include <utility>


// Constructor for the InputPreference class, initializes the command type, device ID, and output device IDs
InputPreference::InputPreference(CommandType header_, std::string deviceID_, std::vector<std::string> devices)
{
    header = header_;
    // std::cout << "copy header success \n";
    deviceID = deviceID_;
    // std::cout << "copy id success \n";

    for (auto &device : devices)
    {
        output_devices_ids.push_back(device);
    }

    // std::cout << "copy array success (InputPreference) \n";
}

// Constructor for the serverConnection class, initializes the device registry and sets up the server address
serverConnection::serverConnection(device_registry &registry, const std::string &serverAddress) : registry_(registry)
{
    server = gethostbyname(serverAddress.c_str()); // An IP ("192.168.8.44") or a name ("server.local")
}

// Destructor for the serverConnection class, closes the socket and joins the listening thread
serverConnection::~serverConnection()
{
    std::cout << "DESTRUCTOR called, sockfd is closed \n";
    running = false;

    if (sockfd != -1)
    {
        close(sockfd);
        sockfd = -1;
    }
    if (listenThread.joinable())
    { // check Hvis thread er aktiv
        listenThread.join();
    }
}

// Function to manage responses from the server (currently empty)
void serverConnection::manageRespond()
{
}

// Function to check if the server connection is running
bool serverConnection::getRunning()
{
    return running;
}

// Function to connect to the server, create a socket, and start listening for messages
void serverConnection::connectToServer()
{
    printf("Starting hub...\n");

    // Create a socket point

    this->sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        printf("ERROR opening socket");
    }
    else
    {
        printf("socket created SUCCESSFULLY\n");
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(config::SERVER_PORT); // hub og server skal være på samme port for at det virker

    // The server's address could not be found (wrong IP or name)
    if (server == nullptr) {
        printf("ERROR: unknown server address\n");
        close(this->sockfd);
        return;
    }

    std::memcpy(&serv_addr.sin_addr.s_addr, server->h_addr, server->h_length);

    printf("Connecting to server...\n");
    if (connect(this->sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("ERROR connecting");
        close(this->sockfd);
        return;
    }
    else
    {
        printf("connection established SUCCESSFULLY\n");
    }

     // Sending hub ID to the server med null termination
    HubStartupPayload startup = {
        "hub--0000000001"
    };

    MessageHeader header = {
        CommandType::HUB_STARTUP,
        sizeof(startup)
    };
    
    sendMessage(this->sockfd, header, payloadToVector(startup));

    // Set the connected flag to true after a successful connection
    connected_ = true;
 
    // Start listening for messages in a separate thread
    listenThread = std::thread(&serverConnection::listen, this);

    listenThread.join();
}

// Function to listen for incoming messages from the server and process them
void serverConnection::listen()
{

    printf("Listening for messages...\n\n");

    int numberOfInputdevices = 0;
    int numberOfOutputdevices = 0;

    while (running)
    {
        // Initialize the message header and payload
        MessageHeader header = {};
        std::vector<char> payload;
        bool headerIsReceived = false;

        // Check if socket is still valid
        if (sockfd < 0)
        {
            std::cout << "Socket error \n";
            std::cout << "sockfd = " << sockfd << "\n";
            return;
        }

        // Sender kun devices en gang 

        //implementer registry.GetOutputdevices() og input --> returner output_devices_ og input_devices_

       // if (numberOfOutputdevices < registry_ /*.get output devices.size()*/) {
            
            /*auto id = registry.getOutputdevices()[numberOfOutputdevices]->getId()*/
            /*send id*/
       //     numberOfOutputdevices++;
       // }
        
      //  if (numberOfInputdevices < registry_ /*.get input devices.size()*/) {
            
            /*auto id = registry.getOutputdevices()[numberOfInputdevices]->getId()*/
            /*send id*/
        //    numberOfInputdevices++;
        //} 

        // headersize = 8
        headerIsReceived = receiveHeader(this->sockfd, header);

        if (!isHeaderValid(header))
        {
            printf("Invalid header received. Payload size: %u\n", header.payload_size);
            continue; // Skip processing this message
        }

        // Process the received message based on the command type
        if (headerIsReceived)
        {
            payload.resize(header.payload_size);
            receivePayload(this->sockfd, header, payload);

            std::cout << "payload data: " << payload.data() << std::endl;

            // Process the message based on the command type
            try
            {
                if (header.command == CommandType::INPUT_PREFERENCES)
                {
                    std::cout << "header command == INPUT_PREFERENCES \n";
                    const InputPreference inputPref = parseInputPreference(header, payload);
                    // clear vector for new prefs
                    // registry_.getInputDeviceById(inputPref.deviceID)->getPref().output_devices.clear();

                   

                    // Check if the input device exists in the registry, and add it if it doesn't
                    Input_device *input = registry_.getInputDeviceById(inputPref.deviceID);
                    if (input == nullptr)
                    {
                        input = registry_.addInputDevice(inputPref.deviceID);
                    }

                    
                    input->clearPrefs(); // Clear existing preferences before adding new ones

                     // for (const auto &id : inputPref.output_devices_ids)
                    // {
                  
                    // }

                    for (const auto &id : inputPref.output_devices_ids)
                    {
                          //     std::cout << "Output id received: " << id << "\n";
                    //     auto output_device_id = registry_.getOutputDeviceById(id);
                    //     registry_.getInputDeviceById(inputPref.deviceID)->addPref(*output_device_id);
                    //     std::cout << "size: "
                    //               << registry_.getInputDeviceById(inputPref.deviceID)->getPref().output_devices.size()
                    //               << "\n";
                        Output_device *output = registry_.getOutputDeviceById(id);
                        if (output == nullptr)
                        {
                            output = registry_.addOutputDevice(id);
                        }
                        input->addPref(*output);
                        std::cout << "Preference: " << inputPref.deviceID << " -> " << id << "\n";
                    }

                }
                else if (header.command == CommandType::OUTPUT_PREFERENCES)
                {
                    std::cout << "header command == OUTPUT_PREFERENCES \n";
                    OutputPreference outputPref = parseOutputPreference(header, payload);
                    registry_.getOutputDeviceById(outputPref.deviceID)
                        ->addPref(outputPref.activationTime, outputPref.value);
                }
                else
                {
                    printf("Unknown command type received: %d\n", header.command);
                    throw std::runtime_error("Unknown command type received");
                }
            }
            catch (const std::exception &e)
            {
                printf("Error processing message: %s\n", e.what());
            }
        }
    }
}

// Function to get the device registry associated with the server connection
device_registry &serverConnection::getRegistry()
{
    return registry_;
}

// Validates the received message header
bool serverConnection::isHeaderValid(const MessageHeader &header)
{
    return (header.payload_size <= BUFSIZE);
}

// Function to parse InputPreference from the received message
InputPreference serverConnection::parseInputPreference(const MessageHeader &header, std::vector<char> &payload)
{
    if (header.command != CommandType::INPUT_PREFERENCES)
    {
        throw std::invalid_argument("Invalid command type for InputPreference");
    }

    // Check if the payload size is valid for InputPreference
    constexpr size_t idSize = 16;
    if (payload.size() < idSize || (payload.size() - idSize) % idSize != 0)
    {
        throw std::runtime_error("Payload size is not valid for InputPreference");
    }

    // Create an InputPreference object and copy the data from the payload
    std::cout << "payload data: " << payload.data() << "\n";
    InputPreferencesPayload inputPref;

    std::memcpy(inputPref.device_id, payload.data(), idSize); // Copy the device ID from the payload
    for (std::size_t offset = idSize; offset + idSize <= payload.size(); offset += idSize)
    {
        const char *outputId = payload.data() + offset; // Pointer to the current output device ID in the payload
        const std::size_t length =
            strnlen(outputId, idSize); // Get the length of the output device ID, ensuring it's null-terminated

        // Only add the output device ID if it's not empty
        if (length != 0)
        {
            inputPref.output_device_ids.emplace_back(outputId, length); // Copy each output device ID from the payload
        }
    }

    // Debugging output to verify the copied data
    // std::cout << "device_id after memcpy: " << inputPref.device_id << "\n";
    // std::cout << "payload data: " << payload.data() << "\n";
    // std::cout << "payload size: " << payload.size() << "\n";
    // std::cout << "inputPref size: " << sizeof(inputPref) << "\n";

    // Validate the device ID
    std::size_t length = strnlen(inputPref.device_id, sizeof(inputPref.device_id));
    if (length == 0 || length == sizeof(inputPref.device_id))
    { // Check if the device ID is null-terminated or empty
        throw std::runtime_error("Device ID is not null-terminated or empty");
    }

    std::cout << "right before Input Prefrence construction \n";

    return {header.command, inputPref.device_id, inputPref.output_device_ids};
}

// Function to parse OutputPreference from the received message
OutputPreference serverConnection::parseOutputPreference(const MessageHeader &header, const std::vector<char> &payload)
{
    // Check if the command type is correct
    if (header.command != CommandType::OUTPUT_PREFERENCES)
    {
        throw std::invalid_argument("Invalid command type for OutputPreference");
    }

    // Check if the payload size is sufficient for OutputPreference
    if (payload.size() < sizeof(OutputPreferencesPayload))
    {
        throw std::runtime_error("Payload size is smaller than expected for OutputPreference");
    }

    // Create an OutputPreference object and copy the data from the payload
    OutputPreferencesPayload outputPref;
    std::memcpy(&outputPref, payload.data(), sizeof(OutputPreferencesPayload));

    // Validate the device ID
    std::size_t length = strnlen(outputPref.device_id, sizeof(outputPref.device_id));
    if (length == 0 || length == sizeof(outputPref.device_id))
    { // Check if the device ID is null-terminated or empty
        throw std::runtime_error("Device ID is not null-terminated or empty");
    }

    // Validate value
    if (outputPref.value < 0.0 || outputPref.value > 1.0)
    {
        throw std::runtime_error("Value must be between 0.0 and 1.0");
    }

    // Return the OutputPreference object
    return OutputPreference{header.command, outputPref.device_id, outputPref.activation_time, outputPref.value};
}

// Function to send an event to the server with the specified device ID, action, and input flag
void serverConnection::eventToServer(const std::string &deviceId, uint8_t action, bool isInput)
{
    // Check if the connection is established before sending the event
    if (!connected_)
    {
        std::cout << "Cannot send event: not connected to server\n";
        return;
    }
    
    // Create an EventPayload object to hold the event data
    EventPayload event = {}; // Create an EventPayload object to hold the event data
    memcpy(event.device_id, deviceId.c_str(), std::min(deviceId.size(), sizeof(event.device_id) - 1));
    event.action = action; // Set the action in the event payload


    // Create a message header for the event, specifying the command type and payload size
    MessageHeader header{};
    header.command = isInput ? CommandType::INPUT_EVENT : CommandType::OUTPUT_EVENT;
    header.payload_size = sizeof(event);

    // Send the message to the server
    std::lock_guard<std::mutex> lock(sendMutex); // Lock the mutex to ensure thread safety during sending
    sendMessage(this->sockfd, header, payloadToVector(event));
}

// Sends a measured temperature value to the server
void serverConnection::sensorToServer(const std::string &deviceId, int32_t hundredths)
{
    if (!connected_)
    {
        std::cout << "Cannot send sensor value: not connected to server\n";
        return;
    }

    SensorValuePayload sensor = {};
    memcpy(sensor.device_id, deviceId.c_str(), std::min(deviceId.size(), sizeof(sensor.device_id) - 1));
    sensor.value = hundredths;

    MessageHeader header{};
    header.command = CommandType::SENSOR_VALUE;
    header.payload_size = sizeof(sensor);

    std::lock_guard<std::mutex> lock(sendMutex); // Same mutex as eventToServer, so messages are never mixed
    sendMessage(this->sockfd, header, payloadToVector(sensor));
}