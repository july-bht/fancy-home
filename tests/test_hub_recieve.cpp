#include <iostream>
#include "../hub/inc/device.h"
#include "../hub/inc/server_connection.h"
#include "../hub/inc/device_registry.h"
#include "../interfaces/net/inc/message.h"
#include <memory>


/*InputPreference testing(device_registry registry) {

    serverConnection sC{registry};

     const MessageHeader header{CommandType::INPUT_PREFERENCES, 100};
     output_device o_one{"output-1"};
     output_device o_two{"output-2"};
     input_device i_one{"input-10000000"};

     char device_id[16] = "input-10000000";

     sC.getRegistry().addInputDevice(&i_one);
    
     o_one.addPref(10,0.5);
     o_two.addPref(12,0.7);
     output_device device[16]{o_one, o_two};

   
     const InputPreferencesPayload payload{device_id, device};

     std::vector<char> payloadVector = payloadToVector(payload);

     const InputPreference inputPref = sC.parseInputPreference(header, payloadVector);

     return inputPref;
}
*/
int main() {

     device_registry registry{};
    serverConnection sC{registry};

     char id_i[16] = "input-100000000"; //syntax gør at \0 sættes til sidst [16]
     char id_o_one[16] = "output-10000000";
     char id_o_two[16] = "output-20000000";
     char id_o_three[16] = "output-30000000";

    // Hub only information - hub knows these devices thorugh UDP with IO
    output_device o_one{id_o_one};
    output_device o_two{id_o_two};
    output_device o_three{id_o_three};
    input_device i_one{id_i};
    registry.addInputDevice(&i_one);
    registry.addOutputDevice(&o_one);
    registry.addOutputDevice(&o_two);
    registry.addOutputDevice(&o_three);


    registry.getOutputDeviceById(id_o_two)->addPref(20,0.7);


   // Server makes OutputPreferencesPayload to send outputp prefs over TCP  
   OutputPreferencesPayload payload_o;
   std::memcpy(payload_o.device_id, id_o_one, sizeof(payload_o.device_id));
   payload_o.activation_time = 10;
   payload_o.value = 0.5;
 
    // Server creates the header and converts the payload to a char vector
    const MessageHeader header_o{CommandType::OUTPUT_PREFERENCES, sizeof(payload_o)};
    std::vector<char> payloadVector_o = payloadToVector(payload_o);

     // send message with header and payload over tcp with sendMessage()
     // hub recieves header and payload recvfrom()
     // Hub handles header and payload recieveHeader() recievePayload()

     // Put payload into struct, then registry

    try {
        if (header_o.command == CommandType::OUTPUT_PREFERENCES) {
            const OutputPreference outputPref = sC.parseOutputPreference(header_o, payloadVector_o);
            // Update preferences
            sC.getRegistry().getOutputDeviceById(outputPref.deviceID)->addPref(outputPref.activationTime, outputPref.value);
            } else {
                 printf("Unknown command type received: %d\n", header_o.command);
            }
    } catch (const std::exception& e) {
         printf("Error processing message: %s\n", e.what());
    }

    // results from the process
    
    std::cout << o_one.getId() << "\n"; // VIrker
    std::cout << o_one.getPref().activationTime << "\n"; // Virker
    std::cout << o_one.getPref().value << "\n"; // Virker
    std::cout << registry.getOutputDeviceById(o_one.getId())->getPref().activationTime << "\n"; // VIrker
    std::cout << "OUTPUT PREFERENCES IS WORKING! \n";
    
    // Inputpreferences

    std::string o_ids[16]; // o_ids with size of 16 
    o_ids[0] = id_o_one;
    o_ids[1] = id_o_two;
    o_ids[2] = id_o_three;

    InputPreferencesPayload payload_i;
    // Initialising payload_i
    std::memcpy(&payload_i.device_id, id_i, sizeof(payload_i.device_id));
    for (const auto& o_id : o_ids) {
          payload_i.addDevice(o_id); 
    }

    const MessageHeader header_i{CommandType::INPUT_PREFERENCES, sizeof(payload_i)};
    std::vector<char> payloadVector_i = payloadToVector(payload_i);


    try {
        if (header_i.command == CommandType::INPUT_PREFERENCES) {
               const InputPreference inputPref = sC.parseInputPreference(header_i, payloadVector_i);
               for (int i = 0; i < inputPref.count; i++) {
                    auto outputDev = inputPref.output_device_ids[i];
                    std::cout << "current id:" << outputDev << "\n";
                    auto output_device_id = sC.getRegistry().getOutputDeviceById(outputDev);
                    sC.getRegistry().getInputDeviceById(inputPref.deviceID)->addPref(*output_device_id);
                }
            } else {
                 printf("Unknown command type received: %d\n", header_i.command);
            }
    } catch (const std::exception& e) {
         printf("Error processing message: %s\n", e.what());
    }

    
    std::cout << i_one.getPref().output_devices[0]->getPref().activationTime << "\n";
    //std::cout << i_one.getPref().output_devices[0]->getPref().value << "\n";
    std::cout << i_one.getPref().output_devices[1]->getPref().activationTime << "\n";
    std::cout << i_one.getPref().output_devices[2]->getPref().activationTime << "\n";

    // error if you try to look at an unitialized output_device;
    
    // check if preferences has been applied (only for activation time here)
    
    for (auto pref : sC.getRegistry().getInputDeviceById(id_i)->getPref().output_devices) {
          std::cout << pref->getPref().activationTime << "\n";
    }

    std::cout << "INPUT PREFERENCES WORKS! \n";
    
    return 0;
}

