#ifndef MESSAGE_H
#define MESSAGE_H

#include <cstdint>
#include <variant>

enum class CommandType : uint8_t {
    // Hub to server
    INPUT_EVENT = 1,
    OUTPUT_EVENT = 2,

    // Server to Hub
    SET_PREFERENCES = 11
};

struct EventPayload {
    char device_id;
    uint8_t action;
};

// The fixed message-header that get sent
struct MessageHeader {
    CommandType command;
    uint32_t payload_size;
};

void sendMessage(int outSocket, const MessageHeader& message);

#endif