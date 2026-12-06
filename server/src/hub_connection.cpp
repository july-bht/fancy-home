#include "../inc/hub_connection.h"

#include <cstring> // std::memcpy
#include <iostream>

#include "../inc/error_log.h" // SRV-5.1: logError()

#include "../../interfaces/net/inc/message.h" // InputPreferencesPayload, payloadToVector(), sendMessage()
#include "../inc/message_check.h"             // MAX_PAYLOAD_SIZE
#include "../inc/hub_connection.h"           // ConnectedHubs

int ConnectedHubs::getHubSocket(const int hubID) {

    std::lock_guard<std::mutex> lock(mutex); // Lock the mutex to ensure thread safety when accessing the hubs vector

  for (const auto &hub : hubs) {
    if (hub.hubID == hubID) {
      return hub.socket;
    }
  }
  return -1; // Return -1 if the hubID is not found
}

void ConnectedHubs::addHub(int socket, const int hubID) {

    std::lock_guard<std::mutex> lock(mutex);

  // Check if the hubID already exists
  for (auto &hub : hubs) {
    if (hub.hubID == hubID) {
      hub.socket = socket; // Update the socket if the hubID already exists
      return;              // Hub ID already exists, do not add it again
    }
  }
  // Add the new hub connection
  hubs.push_back({socket, hubID});
}

// Remove a hub from the list by its socket. Line if the hub has restarted it will have a new socket and should not be removed
void ConnectedHubs::removeHub(int socket) {
    std::lock_guard<std::mutex> lock(mutex);

    // Only remove the hub if it still has this socket
    // If it has restarted it has a new socket and needs to stay in the list
    for (auto it = hubs.begin(); it != hubs.end(); ++it) {
        if (it->socket == socket) {
            hubs.erase(it);
            return;
        }
    }
}

bool ConnectedHubs::sendPreference(int hubID, const std::string &input, const std::vector<std::string> &outputs) {
  InputPreferencesPayload payload{};

  // 1. Every id must fit in 16 bytes with a '\0' at the end, so at most 15 characters
  if (input.empty() || input.size() >= sizeof(payload.device_id)) {
    std::cerr << "Input device ID does not fit the message: " << input << std::endl;
    return false;
  }
  for (const std::string &output : outputs) {
    if (output.empty() || output.size() >= sizeof(payload.device_id)) {
      std::cerr << "Output device ID does not fit the message: " << output << std::endl;
      return false;
    }
  }
  // 2. The payload:
  std::memset(payload.device_id, '\0', sizeof(payload.device_id)); // Clear the device_id array
  std::memcpy(payload.device_id, input.data(), input.size());      // Copy the input device ID into the payload
  payload.output_device_ids = outputs;                             // Copy the output device IDs into the payload

  // 3. Convert the payload to a vector of chars
  std::vector<char> payloadVector = payloadToVector(payload);
  if (payloadVector.size() > MAX_PAYLOAD_SIZE) {
    std::cerr << "Preferences for " << input << " are too big to send" << std::endl;
    return false;
  }
  // Header for the message
  const MessageHeader header{CommandType::INPUT_PREFERENCES, static_cast<std::uint32_t>(payloadVector.size())};

  // 4. find the hub socket and send the message
  std::lock_guard<std::mutex> lock(mutex);
  for (const auto &hub : hubs) {
    if (hub.hubID == hubID) {
      sendMessage(hub.socket, header, payloadVector);
      return true; // Successfully sent the message
    }
  }
  logError("hub " + std::to_string(hubID), "Ikke forbundet. Præferencen er kun gemt");
  return false;
}