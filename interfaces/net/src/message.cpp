#include "../inc/message.h"
#include <sys/socket.h>
#include <cstring>
#include <iostream>
#include <algorithm>

void InputPreferencesPayload::addDevice(const std::string& id) {
    if (id.size() == 15) {
        std::cout << "id recieved \n";
            output_device_ids.push_back(id);
    } else {
            std::cout << "error id either too large or too small \n";
    }
}

void sendMessage(int socket, const MessageHeader &header, const std::vector<char> &payload) {
    // Send the message header
    ssize_t bytes_sent = send(socket, &header, sizeof(header), 0);
    if (bytes_sent != sizeof(header)) {
        // Handle error
        return;
    }

    // Send the payload
    bytes_sent = send(socket, payload.data(), payload.size(), 0);
    if (bytes_sent != static_cast<ssize_t>(payload.size())) {
        // Handle error
        return;
    }
}

bool receiveHeader(int socket, const MessageHeader &header) {
    // Receive the message header
    ssize_t bytes_received = recv(socket, (void*)&header, sizeof(header), 0);
    if(bytes_received < 0) {
        perror("recv()");
        return false;
    }

    std::cout << "header bytes received: " << bytes_received << "\n";

    if (bytes_received != sizeof(header)) {
        std::cout << "error: didnt recieve enough bytes \n";
        return false;
    }

    
    return true;
}

void receivePayload(int socket, const MessageHeader &header, std::vector<char> &payload) {
    // Receive the payload
    //std::cout << "payload size RECEIVED:" << payload.size() << "\n";

        // Bytes received from recv() is stored in bytes_received
        ssize_t bytes_received = recv(socket, payload.data(), header.payload_size, 0);

        // Check for errors in receiving the payload
        if (bytes_received < 0) {
            perror("recv()");
            return;
        }    
        
        std::cout << "payload bytes received: " << bytes_received << "\n";


        // Check if the number of bytes received matches the expected payload size
        if (bytes_received != static_cast<ssize_t>(header.payload_size)) {
            std::cout << "error: didnt receive enough bytes \n";
            return;
        }
        
}

std::vector<char> payloadToVector(const EventPayload &payload) {
    const char* begin = reinterpret_cast<const char*>(&payload);
    std::vector<char> buffer(begin, begin + sizeof(payload));
    return buffer;
}
std::vector<char> payloadToVector(const InputPreferencesPayload& payload) {
    std::vector<char> buffer(payload.device_id, payload.device_id + 16);
    for (const auto& id : payload.output_device_ids) {
        char fixed[16] = {}; // Initialize with zeros
        std::memcpy(fixed, id.data(), std::min<size_t>(id.size(), 15));
        buffer.insert(buffer.end(), fixed, fixed + 16);
    }
    return buffer;
}
std::vector<char> payloadToVector(const OutputPreferencesPayload &payload) {
    const char* begin = reinterpret_cast<const char*>(&payload);
    std::vector<char> buffer(begin, begin + sizeof(payload));
    return buffer;
}
std::vector<char> payloadToVector(const HubStartupPayload &payload) {
    const char* begin = reinterpret_cast<const char*>(&payload);
    std::vector<char> buffer(begin, begin + sizeof(payload));
    return buffer;
}

// Temperature
std::vector<char> payloadToVector(const SensorValuePayload &payload) {
    const char* begin = reinterpret_cast<const char*>(&payload);
    std::vector<char> buffer(begin, begin + sizeof(payload));
    return buffer;
}