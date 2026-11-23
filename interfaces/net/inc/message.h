#ifndef MESSAGE_H
#define MESSAGE_H

#include <cstdint>
#include <vector>
#include "../../../hub/inc/device.h"
#include <algorithm>
#include <cstring>
#include <iostream>

enum class CommandType : uint8_t {
    // Hub to server
    INPUT_EVENT = 1,
    OUTPUT_EVENT = 2,

    // Server to Hub
    INPUT_PREFERENCES = 11,
    OUTPUT_PREFERENCES = 12
};

struct EventPayload {
    char device_id[16];
    uint8_t action;
};

struct InputPreferencesPayload {
    char device_id[16];
    std::vector<std::string> output_device_ids;
    // char output_device_ids[16][16]; // char array of char arrays for 16 bytes, because memcpy  doesnt seem work with vector of strings

    InputPreferencesPayload() {};
    
    void addDevice(const std::string& id) {
        if (id.size() == 15) {
            std::cout << "id recieved \n";
            output_device_ids.push_back(id);
        } else {
            std::cout << "error id either too large or too small \n";
        }
    }
};

struct OutputPreferencesPayload {
    char device_id[16];
    uint32_t activation_time;
    double value;
    OutputPreferencesPayload() {};
};

// The fixed message-header that get sent
struct MessageHeader {
    CommandType command;
    uint32_t payload_size;
};

// The maximum size of the payload in bytes (safety limit to prevent sending too much data)
static_assert(sizeof(MessageHeader) == 8, "MessageHeader must be 8 bytes");
static_assert(sizeof(EventPayload) == 17, "EventPayload must be 17 bytes");

void sendMessage(int socket, const MessageHeader &header, const std::vector<char> &payload);
void receiveHeader(int socket, const MessageHeader &header);
void receivePayload(int socket, const MessageHeader &header, std::vector<char> &payload);

std::vector<char> payloadToVector(const EventPayload &payload);
std::vector<char> payloadToVector(const InputPreferencesPayload& payload);
std::vector<char> payloadToVector(const OutputPreferencesPayload &payload);
 
#endif