#include <iostream>
#include "../hub/inc/device.h"
#include "../hub/inc/server_connection.h"
#include "../hub/inc/device_registry.h"
#include "../interfaces/net/inc/message.h"
#include <memory>

int main() {
    
    device_registry registry{};

  //  char id[16] = "input-100000000";

  

    output_device o_one{"output-1"};
    output_device o_two{"output-2"};
    input_device i_one{"input-100000000"};

    registry.addInputDevice(&i_one);
    registry.addOutputDevice(&o_one);
    registry.addOutputDevice(&o_two);

    serverConnection sC{registry};

    output_device devices[16];
    devices[0] = o_one;
    devices[1] = o_two;

    const InputPreferencesPayload payload{"input-10000000", {devices[0], devices[1]}};
    const OutputPreferencesPayload payload_o{"output-1", 10, 0.4};

    const MessageHeader header{CommandType::INPUT_PREFERENCES, 100};
    const MessageHeader header_o{CommandType::OUTPUT_PREFERENCES, 100};

    std::vector<char> payloadVector = payloadToVector(payload);
    std::vector<char> payloadVector_o = payloadToVector(payload_o);

    try {
        if (header_o.command == CommandType::OUTPUT_PREFERENCES) {
            const OutputPreference outputPref = sC.parseOutputPreference(header_o, payloadVector_o);
            sC.getRegistry().getOutputDeviceById(outputPref.deviceID)->addPref(outputPref.activationTime, outputPref.value);
            } else {
                 printf("Unknown command type received: %d\n", header.command);
            }
    } catch (const std::exception& e) {
         printf("Error processing message: %s\n", e.what());
    }

    try {
        if (header.command == CommandType::INPUT_PREFERENCES) {
            const InputPreference inputPref = sC.parseInputPreference(header, payloadVector);
             for (auto outputDev : inputPref.devices) {
                sC.getRegistry().getInputDeviceById(inputPref.deviceID)->addPref(outputDev);
            }
            } else {
                 printf("Unknown command type received: %d\n", header.command);
            }
    } catch (const std::exception& e) {
         printf("Error processing message: %s\n", e.what());
    }
        
      

    std::cout << o_one.getId() << "\n"; // VIrker
    std::cout << o_one.getPref().activationTime << "\n"; // Virker
    std::cout << o_one.getPref().value << "\n"; // Virker

    std::cout << i_one.getPref().output_devices[0]->getPref().activationTime << "\n";
    std::cout << i_one.getPref().output_devices[1]->getPref().activationTime << "\n";

    std::cout << registry.getOutputDeviceById(o_one.getId())->getPref().activationTime << "\n"; // VIrker
    
    
    return 0;
}

