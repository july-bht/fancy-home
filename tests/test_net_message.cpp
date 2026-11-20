#include <cstdint>
#include <iostream>
#include <vector>
#include "../server/inc/message_check.h"
#include "../interfaces/net/inc/message.h"


void testEvent(const MessageHeader &head, const EventPayload &event) {
    try {
        const char* begin = reinterpret_cast<const char*>(&event);
        std::vector<char> buffer(begin, begin + sizeof(event));
        Event full_event = checkEvent(head, buffer);
        std::cout << "Header: " << static_cast<int>(full_event.command) 
            << " Device ID: " << full_event.deviceId 
            << " Action: " << static_cast<int>(full_event.action) << "\n\n--------------------------------------------\n\n";
    } catch (const std::invalid_argument &e) {
        std::cout << "Error: " << e.what() 
            << "\n\n--------------------------------------------\n\n";
    }
}

void testHeader(const MessageHeader &head) {
    std::cout << "Check Message Header: " << (isHeaderValid(head) ? "Is Valid\n" : "Not Valid\n");
}

int main() {

    // Create EventPayload
    EventPayload event = {
        "knap-0000000001", // device_id using "" to ensure null-termination
        (1 << 0) // action set to 1
    };

    // Create Message
    MessageHeader head = {
        CommandType::INPUT_EVENT, // command type set to INPUT_EVENT
        (uint32_t)sizeof(event) // payload size set to the size of the EventPayload
    };

    testHeader(head);

    testEvent(head, event);

    /************************************************/

    event = EventPayload{
        "knap-0000000002", // device_id using "" to ensure null-termination
        (1 << 0) // action set to 1
    };

    head = MessageHeader{
        CommandType::OUTPUT_EVENT, // command type set to OUTPUT_EVENT
        (uint32_t)sizeof(event) // payload size set to the size of the EventPayload
    };

    testHeader(head);

    testEvent(head, event);
    
    /************************************************/

    event = EventPayload{
        "knap-0000000003", // device_id using "" to ensure null-termination
        (1 << 0) // action set to 1
    };

    head = MessageHeader{
        CommandType::SET_PREFERENCES, // command type set to SET_PREFERENCES (invalid)
        (uint32_t)sizeof(event) // payload size set to the size of the EventPayload
    };

    testHeader(head); // FAILS: header.command is not INPUT_EVENT or OUTPUT_EVENT

    testEvent(head, event);

    /************************************************/

    event = EventPayload{
        "knap-0000000004", // device_id using "" to ensure null-termination
        (1 << 1) // action set to 2 (invalid)
    };

    head = MessageHeader{
        CommandType::INPUT_EVENT, // command type set to INPUT_EVENT
        (uint32_t)sizeof(event) // payload size set to the size of the EventPayload
    };

    testHeader(head);

    testEvent(head, event); // FAILS: event.action > 1

    /************************************************/

    event = EventPayload{
        "knap-0000000005", // device_id using "" to ensure null-termination
        (1 << 0) // action set to 1
    };

    head = MessageHeader{
        CommandType::INPUT_EVENT, // command type set to INPUT_EVENT
        2151241155 // payload size set to the size of the EventPayload
    };

    testHeader(head); // FAILS: header.payload_size > MAX_PAYLOAD_SIZE

    testEvent(head, event);

    /************************************************/

    event = EventPayload{
        {'k', 'n', 'a', 'p', '-', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '6'},
        (1 << 0) // action set to 1
    };

    head = MessageHeader{
        CommandType::INPUT_EVENT, // command type set to INPUT_EVENT
        (uint32_t)sizeof(event) // payload size set to the size of the EventPayload
    };

    testHeader(head);

    testEvent(head, event); // FAILS: device_id is not null-terminated

    /************************************************/

    event = EventPayload{
        {},
        (1 << 0) // action set to 1
    };

    head = MessageHeader{
        CommandType::INPUT_EVENT, // command type set to INPUT_EVENT
        (uint32_t)sizeof(event) // payload size set to the size of the EventPayload
    };

    testHeader(head);

    testEvent(head, event); // FAILS: device_id is empty

    /************************************************/

    event = EventPayload{
        "knap-0000000007", // device_id using "" to ensure null-termination
        0 // action set to 0
    };

    head = MessageHeader{
        CommandType::INPUT_EVENT, // command type set to INPUT_EVENT
        (uint32_t)sizeof(event) // payload size set to the size of the EventPayload
    };

    testHeader(head);

    testEvent(head, event); // FAILS: device_id is empty

    /************************************************/

    event = EventPayload{
        "knap-0000000008", // device_id using "" to ensure null-termination
        (1 << 0) // action set to 0
    };

    head = MessageHeader{
        CommandType::INPUT_EVENT, // command type set to INPUT_EVENT
        (uint32_t)sizeof(event) // payload size set to the size of the EventPayload
    };

    testHeader(head);

    try {
        const char* begin = reinterpret_cast<const char*>(&event);
        std::vector<char> buffer(begin, begin + sizeof(event));
        buffer.push_back('X'); // Add an extra byte to the payload to simulate an invalid payload size
        Event full_event = checkEvent(head, buffer);
        std::cout << "Header: " << static_cast<int>(full_event.command) 
            << " Device ID: " << full_event.deviceId 
            << " Action: " << static_cast<int>(full_event.action) << "\n\n--------------------------------------------\n\n";
    } catch (const std::invalid_argument &e) {
        std::cout << "Error: " << e.what() 
            << "\n\n--------------------------------------------\n\n"; // FAILS: payload size is not equal to sizeof(EventPayload)   
    }

    return 0;
}