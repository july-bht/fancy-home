// UDP server from KNP
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "iknlib.h"
#include <cstring>
#include <strings.h>
#include <dirent.h>
#include <pthread.h>
#include <string.h>
#include <netdb.h>

int main()
{
    // setup stuff
    int sock, length, n;
    socklen_t fromlen;
    struct sockaddr_in server;
    struct sockaddr_in from;
    char buf[1024];
    int portno = PORT;

    // try to open socket
    sock=socket(AF_INET, SOCK_DGRAM, 0);
    // error handling
    if (sock < 0) {
        printf("Couldnt open socket");
        exit(0);
    }
    printf("Opened socket successfully!");
    //
    length = sizeof(server);
    bzero(&server,length);

    server.sin_family=AF_INET;
    server.sin_addr.s_addr=INADDR_ANY;
    server.sin_port=htons(portno);

    //try to bind port
    if (bind(sock,(struct sockaddr *)&server,length)<0) {
        printf("could not bind"); // error handling
        exit(0);
    }
    printf("\nBinded socket successfully!");
    fromlen = sizeof(struct sockaddr_in);

    while (1) {

        // clear message buffer
        memset(buf, 0, sizeof(buf));

        // recieve message
        n = recvfrom(sock,buf,1024,0,(struct sockaddr *)&from,&fromlen);
        if (n < 0) {
            printf("Error recieving"); // error handling
            exit(0);
        }
        // null terminate buffer
        buf[n] = '\0';
        // check if u or U
        if (strcasecmp(buf, "u") == 0) {
            printf("\n[-->] User wants uptime");
            // TODO: read /proc/uptime
            FILE* uptimeFile = fopen("/proc/uptime", "r");
            if (uptimeFile == NULL) {
                printf("Could not open file\n");
                return 1;
            }
            double uptime;
            fscanf(uptimeFile, "%lf", &uptime);
            fclose(uptimeFile);
            printf("\nSending uptime to client\n");
            char buffer[1024];
            sprintf(buffer,"Uptime: %f\n", uptime);
            n = sendto(sock, buffer, strlen(buffer), 0, (struct sockaddr *)&from, fromlen);
            if (n < 0) {
                printf("Error sending"); // error handling
                exit(0);
            }
        // check if l or L
        } else if (strcasecmp(buf, "l") == 0) {
            printf("\n[-->] User wants load avg");

            // open load average file
            FILE* loadavgFile = fopen("/proc/loadavg", "r");
            if (loadavgFile == NULL) { // error handling
                printf("Could not open file\n");
                return 1;
            }
            // floats to store our values
            float load1 = 0.0, load5 = 0.0, load15 = 0.0;
            // Provide 3 separate variables for the 3 distinct float values
            fscanf(loadavgFile, "%f %f %f", &load1, &load5, &load15);
            // close file
            fclose(loadavgFile);
            // print load averages
            printf("\nSending load avg to client\n");
            // make message buffer
            char buffer[1024];
            // put message in message buffer
            sprintf(buffer,"Load Avg: 1min=%.2f, 5min=%.2f, 15min=%.2f\n", load1,load5,load15);
            // send to request side
            n = sendto(sock, buffer, strlen(buffer), 0, (struct sockaddr *)&from, fromlen);
            if (n < 0) {
                printf("failed to send"); // error handling
                exit(0);
            }
        // all other messages should return error
        } else {
            char buffer[1024];
            sprintf(buffer,"Unknown command received: %s\n", buf);
            n = sendto(sock, buffer, strlen(buffer), 0, (struct sockaddr *)&from, fromlen);
            printf("Undefined command recieved, Sending error message to client\n");
            if (n < 0) { // error handling
                printf("failed to send");
                exit(0);
            }
        }
    }
    return 0;
}
