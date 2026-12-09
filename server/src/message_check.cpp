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

  HubStartupPayload hubStartup; // Create a HubStartupPayload object to hold the payload data
  std::memcpy(                  // Copy the payload data into the HubStartupPayload struct.
      &hubStartup,
      payload.data(),
      sizeof(hubStartup));

  // 3. check: the hub id must be text that ends with '\0' inside the 16 bytes
  std::size_t length = strnlen(hubStartup.hub_id, sizeof(hubStartup.hub_id));
  if (length == sizeof(hubStartup.hub_id)) {
    throw std::invalid_argument("Hub ID is not null-terminated");
  }

  // 4. check: it must start with "hub--"
  if (std::strncmp(hubStartup.hub_id, "hub--", 5) != 0) {
    throw std::invalid_argument("Hub ID must start with hub--");
  }

  // 5. check: the number after "hub--" must be 1 or more. ("hub--0000000001" -> 1)
  int hubId = std::atoi(hubStartup.hub_id + 5);
  if (hubId <= 0) {
    throw std::invalid_argument("Hub ID must end with a number from 1");
  }

  // Check a sensor value message (4 checks)
SensorValue checkSensorValue(const MessageHeader &header, const std::vector<char> &payload) {

  // 1. check: it must be a SENSOR_VALUE
  if (header.command != CommandType::SENSOR_VALUE) {
    throw std::invalid_argument("Not a SENSOR_VALUE");
  }

  // 2. check: the payload must have exactly the size of a SensorValuePayload (20 bytes)
  if (payload.size() != sizeof(SensorValuePayload)) {
    throw std::invalid_argument("Wrong SENSOR_VALUE payload size " + std::to_string(payload.size()));
  }

  SensorValuePayload sensor;
  std::memcpy(&sensor, payload.data(), sizeof(sensor));

  // 3. check: the device id must be text that ends with '\0' inside the 16 bytes
  std::size_t length = strnlen(sensor.device_id, sizeof(sensor.device_id));
  if (length == 0 || length == sizeof(sensor.device_id)) {
    throw std::invalid_argument("Device ID is empty or not null-terminated");
  }

  // 4. check: a temperature between -50 and 150 degrees
  if (sensor.value < -5000 || sensor.value > 15000) {
    throw std::invalid_argument("Sensor value out of range " + std::to_string(sensor.value));
  }

  return SensorValue{std::string(sensor.device_id, length), sensor.value / 100.0}; // 2150 -> 21.5
}

  return hubId;
}