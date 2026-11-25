#include "../inc/hub_reader.h"
#include "../../interfaces/net/inc/message.h" // MessageHeader, receiveHeader(), receivePayload()

#include <sys/socket.h> // recv

#include <cerrno>    // errno, EINTR
#include <cstdio>    // perror
#include <exception> // std::exception
#include <iostream>
#include <vector>

#include "../inc/message_check.h" // MessageHeader, isHeaderValid(), checkEvent()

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

void handleHubData(int hubSocket, DatabaseWorker &database) {
  while (true) {
    // 1. Read the fixed header
    MessageHeader header; // Create a MessageHeader object to hold the received header
    if (!receiveHeader(hubSocket, header)) {
      std::cerr << "Failed to receive header, closing connection" << std::endl;
      return; // Skip processing this message and close the connection
    }

    // 2. Close connection if payload_size is too big
    if (!isHeaderValid(header)) {
      std::cerr << "Payload too big (" << header.payload_size << " bytes), closing connection" << std::endl;
      return; // Skip processing this message and close the connection
    }

    // 3. Read exactly payload_size bytes, so the next message starts in the right place
    std::vector<char> payload(header.payload_size); // Create a vector to hold the payload data
    receivePayload(hubSocket, header, payload);     // Receive the payload from the hub socket
    if (payload.size() != header.payload_size) {    // Check if the received payload size matches the expected size
      std::cerr << "Payload size mismatch, closing connection" << std::endl;
      return; // Skip processing this message and close the connection
    }

    // 4. Check the message. One bad message must not stop the server.
    try {
      if (header.command == CommandType::INPUT_EVENT || header.command == CommandType::OUTPUT_EVENT) { // Check if the command is an input or output event
        Event event = checkEvent(header, payload);                                                     // Check the event based on the header and payload
        std::cout << "Received: " << event.deviceId << " = " << int(event.action) << std::endl;        // Print the received event information

        // 5. handle the reading to the database thread
        database.add(event.deviceId, event.action); // Add the event to the database
      } else if (header.command == CommandType::HUB_STARTUP) {
      }

    } catch (const std::exception &e) { // Catch any exceptions thrown during event checking
      std::cerr << "Error processing message: " << e.what() << std::endl;
    }
  }
}