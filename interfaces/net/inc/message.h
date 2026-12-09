#ifndef MESSAGE_H
#define MESSAGE_H

#include <cstdint>
#include <vector>
#include <string>

// The command types for the messages
enum class CommandType : uint8_t {
    // Hub to server
    HUB_STARTUP = 0,
    INPUT_EVENT = 1,
    OUTPUT_EVENT = 2,
    SENSOR_VALUE = 3, // Temperature value

    // Server to Hub
    INPUT_PREFERENCES = 11,
    OUTPUT_PREFERENCES = 12
};

// The payload for an input event message
struct EventPayload {
    char device_id[16];
    uint8_t action;
};

// The payload for a sensor value message 
struct SensorValuePayload {
    char device_id[16];
    int32_t value; // (2150 = 21.50 degrees)
};

// The payload for a hub startup message
struct HubStartupPayload {
    char hub_id[16];
};

// The payload for an input preferences message
struct InputPreferencesPayload {
    char device_id[16];
    std::vector<std::string> output_device_ids;

    InputPreferencesPayload() {};
    
    void addDevice(const std::string& id);
};

// The payload for an output preferences message
struct OutputPreferencesPayload {
    char device_id[16];
    uint32_t activation_time;
    double value;
    OutputPreferencesPayload() {};
};

// The fixed message-header that get sent
struct MessageHeader {
    CommandType command;
    std::uint32_t payload_size;
};

// The maximum size of the payload in bytes (safety limit to prevent sending too much data)
static_assert(sizeof(MessageHeader) == 8, "MessageHeader must be 8 bytes");
static_assert(sizeof(EventPayload) == 17, "EventPayload must be 17 bytes");
static_assert(sizeof(HubStartupPayload) == 16, "HubStartupPayload must be 16 bytes");

// Temperature
static_assert(sizeof(SensorValuePayload) == 20, "SensorValuePayload must be 20 bytes");

void sendMessage(int socket, const MessageHeader &header, const std::vector<char> &payload);
bool receiveHeader(int socket, const MessageHeader &header);
void receivePayload(int socket, const MessageHeader &header, std::vector<char> &payload);

std::vector<char> payloadToVector(const EventPayload &payload);
std::vector<char> payloadToVector(const InputPreferencesPayload& payload);
std::vector<char> payloadToVector(const OutputPreferencesPayload &payload);
std::vector<char> payloadToVector(const HubStartupPayload &payload);

// Temperature
std::vector<char> payloadToVector(const SensorValuePayload &payload);
 
#endif