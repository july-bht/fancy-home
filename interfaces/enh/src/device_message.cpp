#include <sys/socket.h>
#include <vector>
#include "../inc/device_message.h"
#include <cstdio>
#include <netinet/in.h>
#include <iostream>
#include <cstring>
#include <arpa/inet.h>



void sendMessage(int socket, const std::vector<char>& payload, sockaddr_in& destinationAddr) {

        ssize_t bytes_send = sendto(socket, payload.data(), payload.size(), 0, (sockaddr*)&destinationAddr, sizeof(destinationAddr));

        if (bytes_send < 0) {
            perror("error recv()");
        }

        if (bytes_send != payload.size()) {
            std::cout << "error could not send the entire payload \n";
        }

        std::cout << "bytes send: " << bytes_send << "\n";
}

ssize_t recieveMessage(int socket,std::vector<char>& payload, sockaddr_in& senderAddr) {

    socklen_t adress_length = sizeof(senderAddr);

    ssize_t bytes_recieved = recvfrom(socket, payload.data(), payload.size(), 0, (sockaddr*)&senderAddr, &adress_length);

    if (bytes_recieved < 0) {
            perror("error recvfrom()");
    }

    if (bytes_recieved != payload.size()) {
        std::cout << "error could not recieve the entire payload \n";
    }

    std::cout << "bytes recieved: " << bytes_recieved << "\n";


    return bytes_recieved;

}

std::vector<char> toVector(const IOmessage& message) {

    // uint32_t = 4 bytes
    // double = 8 bytes
    // char[16] = 16 bytes 


    // convert to uin32_t

    // 16 + 4 = 20 bytes 

    auto value = message.value;
    value = static_cast<uint32_t>(message.value);

    std::vector<char> buffer(sizeof(message)); 
    std::memcpy(buffer.data(), message.deviceID, 16);
    std::memcpy(buffer.data()+16, &value, sizeof(value));


    return buffer;

}


/*

void sendMessage(int socket, const MessageHeader& header, std::vector<char> payload, sockaddr_in& destAddr) {

        ssize_t header_bytes_send = sendto(socket, &header, sizeof(header), 0, (sockaddr*)&destAddr, sizeof(destAddr));
        
        if (header_bytes_send < 0) {
                perror("recv()");
                return;
        }

        std::cout << "header bytes send: " << header_bytes_send << "\n";

        if (header_bytes_send != sizeof(header)) {
                std::cout << "error not enough bytes send \n"; 
        }

        ssize_t payload_bytes_send = sendto(socket, payload.data(), header.payload_size, 0, (sockaddr*)&destAddr, sizeof(destAddr));

                if (payload_bytes_send < 0) {
                perror("recv()");
                return;
        }

        std::cout << "payload bytes send: " << payload_bytes_send << "\n";

        if (payload_bytes_send != header.payload_size) {
                std::cout << "error not enough bytes send \n"; 
        }
}


void receivePayload(int socket, std::vector<char> &payload) {
 

        ssize_t bytes_received = recvfrom(socket, payload.data(), header.payload_size, 0);
        // Check for errors in receiving the payload
        if (bytes_received < 0) {
            perror("recv()");
            return;
        }    
        
        std::cout << "payload bytes received: " << bytes_received << "\n";


        // Check if the number of bytes received matches the expected payload size
        if (bytes_received != static_cast<ssize_t>(header.payload_size)) {
            std::cout << "error: didnt receive enough bytes \n";
            return;
        }
        
}



//evnetuelt lave det om til en template så den tager imod const T &payload
/*

bool receiveHeader(int socket, const MessageHeader &header) {
    // Receive the message header

    ssize_t bytes_received = recv(socket, (void*)&header, sizeof(header), 0);
    if(bytes_received < 0) {
        perror("recv()");
        return false;
    }

    std::cout << "header bytes received: " << bytes_received << "\n";
    
    if (bytes_received != sizeof(header)) {
        std::cout << "error: didnt recieve enough bytes \n";
        return false;
    }

    
    return true;
}




std::vector<char> payloadToVector(const EventPayload &payload) {
    const char* begin = reinterpret_cast<const char*>(&payload);
    std::vector<char> buffer(begin, begin + sizeof(payload.device_id));
    buffer.push_back(static_cast<char>(payload.action));

    return buffer;
}

std::vector<char> payloadToVector(const InitOutputDevicePayload &payload) {
    const char* begin = reinterpret_cast<const char*>(&payload);
    std::vector<char> buffer(begin, begin + sizeof(payload));
    return buffer;
}

std::vector<char> payloadToVector(const OutputPreference &payload) {

    // uint32_t = 4 bytes
    // double = 8 bytes
    // char[16] = 16 bytes 

    std::vector<char> buffer(sizeof(payload)); 
    std::memcpy(buffer.data(), payload.deviceID, sizeof(payload.deviceID));
    std::memcpy(buffer.data()+16, &payload.activationTime, sizeof(payload.activationTime));
    std::memcpy(buffer.data()+20, &payload.value, sizeof(payload.value));
    
    return buffer;
}

*/