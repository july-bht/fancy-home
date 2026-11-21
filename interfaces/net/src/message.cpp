#include "../inc/message.h"
#include <sys/socket.h>
#include <cstring>
#include <iostream>
#include <iterator>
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
    if (bytes_received != sizeof(header)) {
        // Handle error
        return;
    }
}

void receivePayload(int socket, const MessageHeader &header, const std::vector<char> &payload) {
    // Receive the payload
    ssize_t bytes_received = recv(socket, (void*)payload.data(), header.payload_size, 0);
    if (bytes_received != static_cast<ssize_t>(header.payload_size)) {
        // Handle error
        return;
    }
}

std::vector<char> payloadToVector(const EventPayload &payload) {
    const char* begin = reinterpret_cast<const char*>(&payload);
    std::vector<char> buffer(begin, begin + sizeof(payload));
    return buffer;
}
std::vector<char> payloadToVector(const InputPreferencesPayload& payload) {
    //const char* begin = reinterpret_cast<const char*>(&payload.device_id);
    //std::vector<char> buffer(begin, begin + sizeof(payload));


    // put device_id into char vector
    //const char* begin = reinterpret_cast<const char*>(&payload.device_id);

    std::string device_id = payload.device_id;

    std::vector<char> buffer;
    buffer.insert(buffer.end(), device_id.begin(), device_id.end());

    for (int i = 0; i < payload.count; i++) {
        buffer.insert(buffer.end(), std::begin(payload.output_device_ids[i]), std::end(payload.output_device_ids[i]));
    }

    std::cout << "size before count: " << buffer.size() << "\n";
    std::cout << "count: " << payload.count << "\n";
    buffer.push_back('0' + payload.count);

    //buffer.push_back(static_cast<char>(payload.count));

    std::cout << "size after count: " << buffer.size() << "\n";


    // skriv devices ind i char vector
    //const char* begin_devices = reinterpret_cast<const char*>(&payload.devices);

    //buffer.insert(buffer.end(), begin_devices, begin_devices + sizeof(device));
    
    std::cout << "\nconversion from payload to char vector success \n";

    return buffer;
}
std::vector<char> payloadToVector(const OutputPreferencesPayload &payload) {
    const char* begin = reinterpret_cast<const char*>(&payload);
    std::vector<char> buffer(begin, begin + sizeof(payload));

    //std::vector<char> buffer(sizeof(payload));
    //std::memcpy(buffer.data(), &payload, sizeof(payload));
    return buffer;
}