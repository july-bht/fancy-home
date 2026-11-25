#include "../inc/message_check.h"

#include <cstdlib>   // std::atoi
#include <cstring>   // std::memcpy, strnlen, std::strncmp
#include <stdexcept> // std::invalid_argument
#include <string>    // std::to_string

// than max payloadsize (fx: header.payload_size <= MAX_PAYLOAD_SIZE)
bool isHeaderValid(const MessageHeader &header) {
  return header.payload_size <= MAX_PAYLOAD_SIZE;
}

// Do 4 checks on the payload and return an Event object if all checks pass (otherwise throw an exception).
Event checkEvent(const MessageHeader &header, const std::vector<char> &payload) {

  // 1. check: Only events may come from a hub (by checking the command type).
  if (header.command != CommandType::INPUT_EVENT && header.command != CommandType::OUTPUT_EVENT) { // Check if the command type is not INPUT_EVENT or OUTPUT_EVENT
    throw std::invalid_argument("Unknown command " + std::to_string(static_cast<uint32_t>(header.command)));
  }

  // 2. check: The payload must have exactly the size of an EventPayload.
  if (sizeof(EventPayload) != payload.size()) {
    throw std::invalid_argument("Wrong payload size " + std::to_string(payload.size()));
  }

  // Safely copy the payload bytes into an EventPayload struct for further checks.
  EventPayload event; // Create an EventPayload object to hold the payload data
  std::memcpy(        // Copy the payload data into the EventPayload struct.
      &event,
      payload.data(),
      sizeof(event));

  // 3. Check: The device_id must be text that ends with '\0' inside the 16 bytes.
  std::size_t length =
      strnlen(event.device_id,
              sizeof(event.device_id));                   // Get the length of the device_id string, up to 16 bytes
  if (length == 0 || length == sizeof(event.device_id)) { // Check if the device_id is empty or not null-terminated
    throw std::invalid_argument("Device ID is empty or not null-terminated");
  }

  // 4. Check: The events action must be either 0 or 1.
  if (event.action > 1) {
    throw std::invalid_argument("Invalid action value " + std::to_string(event.action));
  }
  // message_check.cpp: replaces the memcpy at the end
  // length is from check 3, so the '\0' padding is not included
  return Event{header.command, std::string(event.device_id, length), event.action};
}

// Check for hub startup message (5 checks)
int checkStartup(const MessageHeader &header, const std::vector<char> &payload) {

  // 1. check: it must be a HUB_STARTUP
  if (header.command != CommandType::HUB_STARTUP) { // Check if the command type is not HUB_STARTUP
    throw std::invalid_argument("Not a HUB_STARTUP");
  }

  // 2. check: the payload must have exactly the size of a HubStartupPayload (16 bytes)
  if (payload.size() != sizeof(HubStartupPayload)) {
    throw std::invalid_argument("Wrong HUB_STARTUP payload size " + std::to_string(payload.size()));
  }

  // 3. check: the bub id must be text that ends with '\0' inside the 16 bytes

  return hubId;
}