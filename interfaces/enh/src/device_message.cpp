       


void sendAcknowledgment(const std::string &device_id, const sockaddr_in &client_address) {
       // ACK: echo sender deviceId back with value 0xFFFFFFFE for acknowledgment
        uint32_t ack_value = htonl(0xFFFFFFFE);
        unsigned char ack_buffer[PACKET_SIZE];
        std::memcpy(ack_buffer, device_id.c_str(), std::min(device_id.size(), static_cast<size_t>(ID_SIZE)));
        std::memcpy(ack_buffer + ID_SIZE, &ack_value, VALUE_SIZE);
        sendto(socket_fd_, ack_buffer, PACKET_SIZE, 0, reinterpret_cast<sockaddr *>(&client_address), address_length);
}