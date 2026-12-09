#include "../inc/hub_reader.h"
#include "../../interfaces/net/inc/message.h" // MessageHeader, receiveHeader(), receivePayload()

#include <sys/socket.h> // recv

#include <algorithm> // std::find
#include <cerrno>    // errno, EINTR
#include <charconv>
#include <cstdio> // perror
#include <cstring>
#include <exception> // std::exception
#include <iostream>
#include <iterator>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "../../interfaces/net/inc/message.h" // Event, HubStartupPayload, InputPreferencesPayload, payloadToVector()
#include "../inc/message_check.h"             // MessageHeader, isHeaderValid(), checkEvent()

#include "../inc/error_log.h"                 // SRV-5.1: logError()

/* bool reciveHubData(int hubSocket, void *buffer, size_t bufferSize) {
  char *bytes = static_cast<char *>(buffer); // Cast the buffer to a char pointer for byte-wise operations
  std::size_t totalBytesReceived = 0;        // Keep track of the total bytes received

  // Loop until the expected number of bytes is received
  while (totalBytesReceived < bufferSize) {
    ssize_t n = recv(hubSocket, bytes + totalBytesReceived, bufferSize - totalBytesReceived, 0); // Receive data from the hub socket

    // Error handling for recv
    if (n == 0) {
      return false; // The hub has disconnected
    }
    if (n < 0) {
      if (errno == EINTR) {
        continue; // If interrupted by a signal, retry receiving
      } else {
        perror("recv"); // Print the error message
        return false;   // An error occurred
      }
    }
    totalBytesReceived += static_cast<std::size_t>(n); // Update the total bytes received
  }
  return true; // Successfully received the expected number of bytes
} */

bool sendPreferences(ConnectedHubs &connectedHub, Database &db, int hubID) {
  Database::hub hub{};

  if (!db.fetchHubByID(hubID, hub)) {
    throw std::runtime_error("Hub ID not found or lookup failed: " + std::to_string(hubID));
  }

  std::vector<Database::preference> preferences;
  if (!db.fetchPreferencesByHub(hubID, preferences)) {
    throw std::runtime_error("Failed to fetch preferences for hub " + std::to_string(hubID));
  }

  std::map<std::string, std::vector<std::string>> preferencesByInput;
  for (const Database::preference &preference : preferences) {
    preferencesByInput[preference.input_id].push_back(preference.output_id);
  }

  for (const auto &[inputId, outputIds] : preferencesByInput) {
    // InputPreferencesPayload preferencePayload{};
    // if (inputId.empty() ||
    //     inputId.size() >= sizeof(preferencePayload.device_id)) {
    //   throw std::runtime_error("Input device ID does not fit the protocol payload");
    // }
    // for (const std::string &outputId : outputIds) {
    //   if (outputId.empty() ||
    //       outputId.size() >= sizeof(preferencePayload.device_id)) {
    //     throw std::runtime_error("Output device ID does not fit the protocol payload");
    //   }
    // }

    // std::fill(std::begin(preferencePayload.device_id),
    //           std::end(preferencePayload.device_id), '\0');
    // std::memcpy(preferencePayload.device_id, inputId.data(), inputId.size());
    // preferencePayload.output_device_ids = outputIds;

    // std::vector<char> responsePayload = payloadToVector(preferencePayload);
    // if (responsePayload.size() > MAX_PAYLOAD_SIZE) {
    //   throw std::runtime_error("Preferences payload exceeds the protocol limit");
    // }
    // const MessageHeader responseHeader{
    //     CommandType::INPUT_PREFERENCES,
    //     static_cast<std::uint32_t>(responsePayload.size())};
    // sendMessage(hubSocket, responseHeader, responsePayload);

    // Send the preferences to the hub using the ConnectedHubs class
    if (!connectedHub.sendPreference(hubID, inputId, outputIds)) {
      return false;
    }
  }

  return true; // Successfully sent all preferences
}

void handleHubData(int hubSocket, DatabaseWorker &database, Database &db, ConnectedHubs &connectedHubs) {

  std::string hubName = "ukendt hub"; // SRV-5.1: "hub 1" after HUB_STARTUP. Used in the error log

  while (true) {
    // 1. Read the fixed header
    MessageHeader header; // Create a MessageHeader object to hold the received header
    if (!receiveHeader(hubSocket, header)) {
      logError(hubName, "Forbindelsen er lukket");
      return; // Skip processing this message and close the connection
    }

    // 2. Close connection if payload_size is too big
    if (!isHeaderValid(header)) {
      logError(hubName, "Payload for stor (" + std::to_string(header.payload_size) + " bytes). Forbindelsen lukkes");
      return; // Skip processing this message and close the connection
    }

    // 3. Read exactly payload_size bytes, so the next message starts in the right place
    std::vector<char> payload(header.payload_size); // Create a vector to hold the payload data
    receivePayload(hubSocket, header, payload);

    // 4. Check the message. One bad message must not stop the server.
    try {
      if (header.command == CommandType::INPUT_EVENT || header.command == CommandType::OUTPUT_EVENT) {
        Event event = checkEvent(header, payload);
        std::cout << "Received: " << event.deviceId << " = " << int(event.action) << std::endl;

        // 5. handle the reading to the database thread
        database.add(event.deviceId, event.action); // Add the event to the database

      } else if (header.command == CommandType::SENSOR_VALUE) {
        
        SensorValue sensor = checkSensorValue(header, payload);
        std::cout << "Received: " << sensor.deviceId << " = " << sensor.value << std::endl;
        database.add(sensor.deviceId, sensor.value); // Saved in READINGS like the events
        
      } else if (header.command == CommandType::HUB_STARTUP) {
        // std::cout << "Received HUB_STARTUP message" << std::endl;

        // if (payload.size() != sizeof(HubStartupPayload)) {
        //   throw std::invalid_argument("Wrong HUB_STARTUP payload size");
        // }

        // HubStartupPayload startup{};
        // std::memcpy(&startup, payload.data(), sizeof(startup));
        // // check if the hub_id is null-terminated
        // const char *idEnd = std::find(std::begin(startup.hub_id), std::end(startup.hub_id), '\0');
        // if (idEnd == std::end(startup.hub_id)) {
        //   throw std::invalid_argument("Hub ID is not null-terminated");
        // }

        // // id == "hub--0000000001" -> hubId == 1
        // int hubID = std::strtoll(startup.hub_id + 5, nullptr, 10);
        // if (hubID <= 0) {
        //   throw std::invalid_argument("Hub ID must be a positive decimal integer");
        // }

        // connectedHubs.addHub(hubSocket, hubID);

        // if (!sendPreferences(hubSocket, db, hubID)) {
        //   throw std::runtime_error("Failed to send preferences for hub " + std::to_string(hubID));
        // }

        std::cout << "Received HUB_STARTUP message" << std::endl;

        // The 5 checks are in message_check.cpp. "hub--0000000001" -> 1
        int hubID = checkStartup(header, payload);

        connectedHubs.addHub(hubSocket, hubID);

        hubName = "hub " + std::to_string(hubID); // SRV-5.1: from now on the log says which hub

        if (!sendPreferences(connectedHubs, db, hubID)) {
          throw std::runtime_error("Failed to send preferences for hub " + std::to_string(hubID));
        }

      } else {
        logError(hubName, "Ukendt kommando " + std::to_string(static_cast<uint32_t>(header.command))); // Print an error message for unknown commands
      }

    } catch (const std::exception &e) { // Catch any exceptions thrown during event checking
      logError(hubName, std::string("Fejl i besked: ") + e.what());
    }
  }
}