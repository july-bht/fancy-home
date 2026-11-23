#include "../inc/server_connection.h"
#include "../inc/device_registry.h"
#include "../inc/device.h"
#include "../../interfaces/net/inc/message.h"
#include <thread>
#include <chrono>
#include <iostream>
#include <atomic>

std::atomic<bool> running(true);

void printOuputPrefs(device_registry& registry) {

    auto test_1 = registry.getInputDeviceById("input-100000000")->getPref();
    auto test_2 = registry.getOutputDeviceById("output-10000000")->getPref();
    while (running) {
        //std::cout << test_1.output_devices.size();
        std::cout << "test_2_live activation time: " << test_2.activationTime << "\n";
        std::cout << "test_2_live value: " << test_2.value << "\n";
      //  if (test_1.output_devices.size() > 0) {
      //      for (const auto& ids : test_1.output_devices) {
            
     //           std::cout <<  "live connected outpud devices time_1: " << ids->getId() << "\n";
     //       }
    }
        //std::cout << "no output devices yet \n";

        std::this_thread::sleep_for(std::chrono::milliseconds(500));

    std::cout << "stopped \n";
    

}

void runServer(serverConnection& sC) {
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "server started running \n";
    sC.connectToServer();
}

int main() {
    std::cout << "Starting test" << std::endl;  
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

    int before = registry.getOutputDeviceById("output-10000000")->getPref().activationTime;
    auto before_ = registry.getInputDeviceById("input-100000000")->getPref();
    // Connect to the server and start listening for messages
    // Check registry for changes
   
    
    
    //std::thread serverThread(runServer, std::ref(sC));
    //std::thread manageRegistry(printOuputPrefs, std::ref(registry));

    //std::this_thread::sleep_for(std::chrono::seconds(3));
    //running = false;

    //manageRegistry.join();
    //serverThread.join();
    sC.connectToServer();
    std::cin.get();

    auto test_2 = registry.getOutputDeviceById("output-10000000")->getPref();
    auto before_1 = registry.getInputDeviceById("input-100000000")->getPref();

    std::cout << "BEFORE preferences: " << before << "\n";
    std::cout << "AFTER activation time: " << test_2.activationTime << "\n";

    std::cout << "preferences for " << "input-100000000 \n";

    for (auto id : before_1.output_devices) {
        std::cout << "connected device ids: " << id << "\n";
    }
    
    return 0;
}