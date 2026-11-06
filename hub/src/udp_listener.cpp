// Server side implementation of UDP client-server model
#include <bits/stdc++.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8008
#define MAX 1024

void udpserver()
{
    int sockfd;
    char buffer[MAX];

    struct sockaddr_in servaddr, cliaddr;

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
    {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    memset(&cliaddr, 0, sizeof(cliaddr));

    // Filling server information
    servaddr.sin_family = AF_INET; // IPv4
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket with the server address
    printf("Binding...\n");
    if (bind(sockfd, (const struct sockaddr *)&servaddr,
             sizeof(servaddr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    socklen_t len;
    int n;

    len = sizeof(cliaddr); // len is value/result

    // Listen
    printf("Listening...\n");
    while (1)
    {

        n = recvfrom(sockfd, (char *)buffer, MAX,
                     MSG_WAITALL, (struct sockaddr *)&cliaddr,
                     &len);

        // add null terminator to buffer
        buffer[n] = '\0';

        // Print message from client
        printf("Recieved message from Client : %s\n", buffer);

        // check preferences

        // send to output device with ID and value
        /* sendto(sockfd, (const char *)#, strlen(hello),
               MSG_CONFIRM, (const struct sockaddr *)&cliaddr,
               len); */
        printf("Message sent\n");
    }
}
