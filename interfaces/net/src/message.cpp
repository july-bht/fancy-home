#include "../inc/message.h"
#include <sys/socket.h>


void sendMessage(int socket, const MessageHeader &header, const std::vector<char> &payload) {
    // Send the message header
    ssize_t bytes_sent = send(socket, &header, sizeof(header), 0);
    if (bytes_sent != sizeof(header)) {
        // Handle error
        return;
    }

    // Send the payload
    bytes_sent = send(socket, payload.data(), payload.size(), 0);
    if (bytes_sent != static_cast<ssize_t>(payload.size())) {
        // Handle error
        return;
    }
}