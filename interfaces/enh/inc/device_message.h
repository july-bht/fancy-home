#ifndef DEVICE_MESSAGE_H
#define DEVICE_MESSAGE_H

#include <vector>
#include <cstdint>
#include "../../../hub/inc/udp_listener.h"
//struct outputDataPayload {};
#include <netinet/in.h>


struct OutputPreference {
    char deviceID[16]{};
    uint32_t activationTime;
    double value;
};

enum class CommandType : uint8_t {
    // Hub to server
    INPUT_EVENT = 1,
    INIT_OUTPUT_DEVICE = 2,
    OUTPUT_EVENT = 3,
    ACK = 4
};

struct EventPayload {
    char device_id[16];
    std::uint8_t action;
};

struct InitOutputDevicePayload { //på hub side lav et map med device_id som key og ip_adresse som value
    char device_id[16];
    char ip_adress[15];
};

struct MessageHeader {
    CommandType command;
    uint32_t payload_size;
};

static_assert(sizeof(MessageHeader) == 8, "MessageHeader must be 8 bytes");
static_assert(sizeof(EventPayload) == 17, "EventPayload must be 17 bytes");

void sendMessage(int socket, const MessageHeader& header, std::vector<char> payload, sockaddr_in& destAddr);
bool receiveHeader(int socket, const MessageHeader &header);
void receivePayload(int socket, const MessageHeader &header, std::vector<char> &payload);

// input
std::vector<char> payloadToVector(const EventPayload &payload);
std::vector<char> payloadToVector(const InitOutputDevicePayload &payload);
std::vector<char> payloadToVector(const OutputPreference &payload);

//send()
//void sendAcknowledgement() {}


//recv()

#endif // DEVICE_MESSAGE_H