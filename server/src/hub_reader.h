#include "../inc/hub_reader.h"

#include <sys/socket.h> // recv

#include <cerrno>    // errno, EINTR
#include <cstdio>    // perror
#include <exception> // std::exception
#include <iostream>
#include <vector>

#include "../inc/message_check.h" // MessageHeader, isHeaderValid(), checkEvent()

bool reciveHubData(int hubSocket, void *buffer, size_t bufferSize) {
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
      totalBytesReceived += n; // Update the total bytes received
    }
    return true; // Successfully received the expected number of bytes
  }

  void handleHubData(int hubSocket, DatabaseWorker &database) {
    while (true) {
      // 1. Read the fixed header
      MessageHeader header; // Create a MessageHeader object to hold the received header

      // Error handling for receiveHubData
      if (!receiveHubData(hubSocket, &header, sizeof(header))) {
        std::cout << "Hub disconnected" << std::endl;
        return;
      }

      // 2. Close connection if payload_size is too big

      // 3. Read exactly payload_size bytes, so the next message starts in the right place

      // 4. Check the message. One bad message must not stop the server.

      // 5. handle the reading to the database thread
    }
  }