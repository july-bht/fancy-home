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

struct PreferencesPayload {
    uint8_t auto_turn_off_s;
    uint8_t light_brightness;
};

using Payload = std::variant<EventPayload, PreferencesPayload>;

struct Message {
    CommandType command;
    Payload payload;
};

void sendMessage(int outSocket, const Message& message);



#endif