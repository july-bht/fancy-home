#include "../inc/message.h"
#include <sys/socket.h>


void sendMessage(int socket, const MessageHeader &header, const std::vector<char> &payload) {
    // Send the raw bytes of the header; it is binary data, not a C string.
    send(outSocket, &message, sizeof(message), 0);

}