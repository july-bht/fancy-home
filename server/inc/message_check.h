// Checks messages from a hub against the message format (SRV-1.2).
// We have no sockets in here, so it can be unit tested.
#ifndef MESSAGE_CHECK_H
#define MESSAGE_CHECK_H

#include <cstdint>
#include <string>
#include <vector>

#include "../../interfaces/net/inc/message.h"

// Maximum payload size for a message, defined as 1 KB (1024 bytes).
constexpr uint32_t MAX_PAYLOAD_SIZE = 1024; // 1 KB 

// A checked event from a hub.
struct Event {
    CommandType command; // INPUT_EVENT or OUTPUT_EVENT
    std::string deviceId; 
    uint8_t action;      // 1 byte for action (0 or 1)
};

// Boolean to indicate whether the message header is valid (true) or invalid (false) based on the payload size check.
bool isHeaderValid(const MessageHeader &header); // returns true if header.payload_size <= MAX_PAYLOAD_SIZE, false otherwise

// Function to check the validity of an event message based on the provided header and payload.
// It performs the following checks:
// 1. Only events may come from a hub (if statement).
// 2. The payload must have exactly the size of an EventPayload.
// 3. The device_id must be text that ends with '\0' inside the 16 bytes (if statement).
// 4. The event.action must be 0 or 1 (if statement).
// If all checks pass, it returns an Event object containing the command type, device ID, and action. If any check fails, it throws a std::invalid_argument exception with an appropriate error message.
Event checkEvent(const MessageHeader &header, const std::vector<char> &payload); // vector<char> is used to represent the payload, allowing for flexible handling of the incoming data.

// Check for hub startup message
int checkStartup(const MessageHeader &header, const std::vector<char> &payload);

// A checked sensor value, e.g. TEMP-87EfA5ZqvJ = 21.5
struct SensorValue {
    std::string deviceId;
    double value; // In degrees, e.g. 21.5
};

// Checks a SENSOR_VALUE message. Throws if it is wrong
SensorValue checkSensorValue(const MessageHeader &header, const std::vector<char> &payload);

#endif // MESSAGE_CHECK_H