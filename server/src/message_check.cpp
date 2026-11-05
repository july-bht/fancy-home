#include "../inc/message_check.h"

#include <cstring>    // std::memcpy, strnlen
#include <stdexcept>  // std::invalid_argument


// TODO: implemet the bool so it checks if the headers payloadsize is smaller than max payloadsize (fx: header.payload_size <= MAX_PAYLOAD_SIZE)

// TODO: 1. Only events may come from a hub (if statement)

// TODO: 2. The payload must have exactly the size of an EventPayload

// TODO: Make it safe by copying the bytes into the struct (std::memcpy)

// TODO: 3. device_id must be text that ends with '\0' inside the 16 bytes (if statement)

// TODO: 4.event.action must be 0 or 1 (if statement)

// TODO: make sure the Event object checkEvent returns the right data

