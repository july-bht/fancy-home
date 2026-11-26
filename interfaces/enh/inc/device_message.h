#ifndef DEVICE_MESSAGE_H
#define DEVICE_MESSAGE_H

#include <vector>
#include <cstdint>
#include "../../../hub/inc/udp_listener.h"
//struct outputDataPayload {};
#include <netinet/in.h>



// if id contains "BUTN-xxxxxxxxxx" --> Input enhed, if "LIGH-xxxxxxxxx" --> Out put

struct IOmessage {
    char deviceID[16]{};
   // uint32_t activationTime;
    uint32_t value; //cast fra double til uint32_t
};

static_assert(sizeof(IOmessage) == 20, "IO message must be 20 bytes");

std::vector<char> toVector(const IOmessage& message);
ssize_t recieveMessage(int socket, std::vector<char>& payload, sockaddr_in& senderAddr);
void sendMessage(int socket, const std::vector<char>& payload, sockaddr_in& destinationAddr);



 
/*
struct EventPayload {
    char device_id[16];
    std::uint8_t action;
};

struct InitOutputDevicePayload { //på hub side lav et map med device_id som key og ip_adresse som value
    char device_id[16];
    char ip_adress[15];
};
*/
/*

};

*/




//static_assert(sizeof(MessageHeader) == 8, "MessageHeader must be 8 bytes");
//static_assert(sizeof(EventPayload) == 17, "EventPayload must be 17 bytes");

//void sendMessage(int socket, const MessageHeader& header, std::vector<char> payload, sockaddr_in& destAddr);
//bool receiveHeader(int socket, const MessageHeader &header);
//void receivePayload(int socket, const MessageHeader &header, std::vector<char> &payload);

// input
//std::vector<char> payloadToVector(const EventPayload &payload);
//std::vector<char> payloadToVector(const InitOutputDevicePayload &payload);
//std::vector<char> payloadToVector(const OutputPreference &payload);

//send()
//void sendAcknowledgement() {}


//recv()

#endif // DEVICE_MESSAGE_H



/*


struct MessageHeader {
    CommandType command;
    uint32_t payload_size;

enum class CommandType : uint8_t {
    // Hub to server
    INPUT_EVENT = 1,
    INIT_OUTPUT_DEVICE = 2,
    OUTPUT_EVENT = 3
};
*/