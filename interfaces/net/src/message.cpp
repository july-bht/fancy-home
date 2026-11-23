#include "../inc/message.h"
#include <sys/socket.h>
#include <fcntl.h>
#include <cstring>
#include <iostream>
#include <iterator>
#include <cstddef>
#include <cerrno> // Include errno for error handling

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

void receiveHeader(int socket, const MessageHeader &header) {
    // Receive the message header
    ssize_t bytes_received = recv(socket, (void*)&header, sizeof(header), 0);
    std::cout << "header bytes: " << bytes_received << "\n";
    if(bytes_received < 0) {
        perror("recv()");
    }

    if (bytes_received != sizeof(header)) {
        // Handle error
        std::cout << "error \n";
        return;
    }
}

void receivePayload(int socket, const MessageHeader &header, std::vector<char> &payload) {
    // Receive the payload
    ssize_t received = 0;
        ssize_t bytes_received = recv(socket, payload.data(), header.payload_size, 0);
        std::cout << "payload bytes: " << bytes_received << "\n";
        received += bytes_received;

        
        if (bytes_received == -1) {
            std::cerr << "recv error: " << strerror(errno)
              << " (" << errno << ")\n";
     
            }
   
    
    
    //     if (bytes_received != static_cast<ssize_t>(header.payload_size)) {
        // Handle error
     //   return;
   // }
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