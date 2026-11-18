#include "../inc/server_connection.h"
#include <iostream>
#include <fstream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <string.h>
#include <cinttypes>

serverConnection::serverConnection() {
    server = gethostbyname("100.88.31.94"); // MC's IP RPi
}

serverConnection::~serverConnection() {
    close(sockfd);
    if (listenThread.joinable()) { // check Hvis thread er aktiv
        listenThread.join();
    }
}

// Listens for incoming messages from the server and handles them accordingly

void serverConnection::connectToServer(/*const Message& msg*/) {
    printf("Starting hub...\n");  
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        printf("ERROR opening socket");

    printf("Connecting to server...\n\n");
    
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    
    bcopy((char *)server->h_addr_list[0], (char *)&serv_addr.sin_addr.s_addr, server->h_length);
    
    serv_addr.sin_port = htons(config::HUB_PORT);
    if (connect(sockfd,(struct sockaddr *) &serv_addr,sizeof(serv_addr)) < 0) 
        printf("ERROR connecting");      

    listenThread = std::thread(&serverConnection::listen, this);
}

void serverConnection::listen(device_registry registry) {

    int n;
    socklen_t len = sizeof(serv_addr);
    uint8_t buffer[BUFSIZE]; 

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

        // input

        // clear buffer
        bzero(buffer,sizeof(buffer));
    }  
}