#include "../inc/message.h"
#include <iostream>

void sendMessage(int outSocket, const char* message) {
    send(outSocket, message, strlen(message), 0);
}