#include "../inc/message.h"
#include <iostream>
#include <sys/socket.h>
#include <string.h>

void sendMessage(int outSocket, MessageHeader message) {
    
    char m[1000];

    sprintf(m, (char*)&message);

    send(outSocket, m, strlen(m), 0);

}