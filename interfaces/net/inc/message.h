#ifndef MESSAGE_H
#define MESSAGE_H

#include <cstdint>
#include <vector>

enum class CommandType : uint8_t {
    // Hub to server
    HUB_STARTUP = 0,
    INPUT_EVENT = 1,
    OUTPUT_EVENT = 2,

    // Server to Hub
    SET_PREFERENCES = 11
};

struct EventPayload {
    char device_id[16];
    uint8_t action;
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
void receivePayload(int socket, const MessageHeader &header, const std::vector<char> &payload);

std::vector<char> payloadToVector(const EventPayload &payload);

#endif