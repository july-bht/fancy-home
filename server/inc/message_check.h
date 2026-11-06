// Checks messages from a hub against the message format (SRV-1.2).
// We have no sockets in here, so it can be unit tested.
#ifndef MESSAGE_CHECK_H
#define MESSAGE_CHECK_H

#include <cstdint>
#include <string>
#include <vector>

#include "../../interfaces/net/inc/message.h"

// TODO: set an max payload - define size:
constexpr uint32_t MAX_PAYLOAD_SIZE = 1024; // 1 KB 

// TODO:make a structure to check eevents from hup

// Event structure to represent the event message format
// This structure is used to validate the event messages received from the hub.
// It contains the command type, device ID, and action associated with the event.
// The device ID is a fixed-size character array of 16 bytes, and the action is a single byte (0 or 1).
// The structure is designed to match the expected format of event messages, allowing for easy validation and processing of incoming events.
// The Event structure is used in conjunction with the message checking functions to ensure that the received event messages conform to the expected format and contain valid data.
struct Event {
    CommandType command; // 1 byte for command type
    char deviceId[16];   // 16 bytes for device ID
    uint8_t action;      // 1 byte for action (0 or 1)
};

// TODO:Make sure to return true if payload size is smalll enough to read(bool)

// Boolean to indicate whether the message header is valid (true) or invalid (false) based on the payload size check.
bool isHeaderValid(const MessageHeader &header); // returns true if header.payload_size <= MAX_PAYLOAD_SIZE, false otherwise

// TODO:make an Event object to checks the header and payload together (Returns the event if it is valid / Throws std::invalid_argument if if it isnt)

// Function to check the validity of an event message based on the provided header and payload.
// It performs the following checks:
// 1. Only events may come from a hub (if statement).
// 2. The payload must have exactly the size of an EventPayload.
// 3. The device_id must be text that ends with '\0' inside the 16 bytes (if statement).
// 4. The event.action must be 0 or 1 (if statement).
// If all checks pass, it returns an Event object containing the command type, device ID, and action. If any check fails, it throws a std::invalid_argument exception with an appropriate error message.
Event checkEvent(const MessageHeader &header, const std::vector<char> &payload); // vector<char> is used to represent the payload, allowing for flexible handling of the incoming data.


#endif // MESSAGE_CHECK_H