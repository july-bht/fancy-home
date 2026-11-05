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

// TODO:Make sure to return true if payload size is smalll enough to read(bool)

// TODO:make an Event object to checks the header and payload together (Returns the event if it is valid / Throws std::invalid_argument if if it isnt)



#endif // MESSAGE_CHECK_H