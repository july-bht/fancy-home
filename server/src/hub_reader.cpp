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