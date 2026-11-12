#include "../inc/server_connection.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h> 
#include <netinet/in.h>
#include <iostream>
#include <fstream>
#include <string.h>
#include <cinttypes>

#define PORT 4400 // Port number for the server connection
#define BUFSIZE 1000

serverConnection::serverConnection() {

}

// Listens for incoming messages from the server and handles them accordingly
void serverConnection::listen(/*const Message& msg*/) {
    printf("Starting hub...\n");

    int sockfd, n;
    struct sockaddr_in serv_addr;
    struct hostent *server = gethostbyname("100.88.31.94"); // MC's IP RPi
    socklen_t len = sizeof(serv_addr);
    uint8_t buffer[BUFSIZE];   
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        printf("ERROR opening socket");

    printf("Connect...\n\n");
    
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    
    bcopy((char *)server->h_addr_list[0], (char *)&serv_addr.sin_addr.s_addr, server->h_length);
    
    serv_addr.sin_port = htons(PORT);
    if (connect(sockfd,(struct sockaddr *) &serv_addr,sizeof(serv_addr)) < 0) 
        printf("ERROR connecting");

    
    printf("Listening for messages...\n\n");
    while(true) {
        int n = recvfrom(sockfd, buffer, BUFSIZE, MSG_WAITALL,
                     (struct sockaddr *)&serv_addr, &len); 
        
        // Copying the first 16 bytes of the buffer to deviceid
        char deviceid[16];
        strncpy(deviceid, (char*)buffer, sizeof(deviceid) - 2);
        deviceid[16] = '\0';
        
        printf("Received message from server: %s\n", deviceid);

        // Receiving preference message from the server
        //const std::vector<char> &payload
        // std::vector<char> preferences;
        // strncpy(preferences, buffer[17], sizeof(preferences) - 1);
        
        // Print the received preferences
        // printf("Received preferences: %s\n", );

        // clear buffer
        bzero(buffer,sizeof(buffer));
    }        
}