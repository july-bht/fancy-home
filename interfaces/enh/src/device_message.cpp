#include <sys/socket.h>
#include <vector>
#include "../inc/device_message.h"
#include <cstdio>
#include <iostream>


void sendMessage(int socket, const MessageHeader& header, std::vector<char> payload) {

        ssize_t header_bytes_send = send(socket, &header, sizeof(header), 0);
        
        if (header_bytes_send < 0) {
                perror("recv()");
                return;
        }

        std::cout << "header bytes send: " << header_bytes_send << "\n";

        if (header_bytes_send != sizeof(header)) {
                std::cout << "error not enough bytes send \n"; 
        }

        ssize_t payload_bytes_send = send(socket, payload.data(), header.payload_size, 0);

                if (payload_bytes_send < 0) {
                perror("recv()");
                return;
        }

        std::cout << "payload bytes send: " << payload_bytes_send << "\n";

        if (payload_bytes_send != header.payload_size) {
                std::cout << "error not enough bytes send \n"; 
        }
}

bool recieveHeader(const MessageHeader& header) {

        

        return true;
}


/*void sendAcknowledgment(const std::string &device_id, const sockaddr_in &client_address) {
       // ACK: echo sender deviceId back with value 0xFFFFFFFE for acknowledgment
        uint32_t ack_value = htonl(0xFFFFFFFE);
        unsigned char ack_buffer[PACKET_SIZE];
        std::memcpy(ack_buffer, device_id.c_str(), std::min(device_id.size(), static_cast<size_t>(ID_SIZE)));
        std::memcpy(ack_buffer + ID_SIZE, &ack_value, VALUE_SIZE);
        sendto(socket_fd_, ack_buffer, PACKET_SIZE, 0, reinterpret_cast<sockaddr *>(&client_address), address_length);
}

*/