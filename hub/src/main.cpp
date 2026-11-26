#include "../inc/server_connection.h"
#include "../inc/device_registry.h"
#include "../inc/device.h"
#include "../../interfaces/net/inc/message.h"
#include <thread>
#include <chrono>
#include <iostream>
#include <atomic>

// Global atomic variable to control the running state of the server connection
std::atomic<bool> running = true;

// Function to print the output preferences of devices in the registry
void printOuputPrefs(device_registry& registry) {
    while (running) {
        
        auto test_o = registry.getOutputDeviceById("LGHT-J03Z1GIrfc")->getPref();
        std::cout << "test_o_live activation time: " << test_o.activationTime << "\n";
        std::cout << "test_o_live value: " << test_o.value << "\n";

        // Live data from registry
        /*         
        auto test_1 = registry.getInputDeviceById("input-100000000")->getPref();
        auto test_2 = registry.getOutputDeviceById("output-10000000")->getPref();

        //std::cout << test_1.output_devices.size();
        std::cout << "test_2_live activation time: " << test_2.activationTime << "\n";
        std::cout << "test_2_live value: " << test_2.value << "\n";
        if (test_1.output_devices.size() > 0) {
            for (const auto& ids : test_1.output_devices) {
                std::cout <<  "live connected output devices time_1: " << ids->getId() << "\n";
            }
        } else {
            std::cout << "no output device connected \n";
        } 
        */

        // Testing input device        


        std::this_thread::sleep_for(std::chrono::milliseconds(500));    
    }
     std::cout << "stopped \n";
}

// Function to run the server connection in a separate thread
void runServer(serverConnection& sC) {
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "server started running \n";
    sC.connectToServer();
}

// Main function to initialize the device registry, server connection, and manage the running state
int main() {
    std::cout << "Starting test" << std::endl;  
    device_registry registry{};
    serverConnection sC{std::ref(registry)};

    
    char id_i[16] = "input-100000000"; //syntax gør at \0 sættes til sidst [16]
     char id_o_one[16] = "output-10000000";
     char id_o_two[16] = "output-20000000";
     char id_o_three[16] = "output-30000000";
    char id_o_test[16] = "LGHT-J03Z1GIrfc";
    // Hub only information - hub knows these devices thorugh UDP with IO
    output_device o_one{id_o_one};
    output_device o_two{id_o_two};
    output_device o_test{id_o_test};
    output_device o_three{id_o_three};
    input_device i_one{id_i};
    registry.addInputDevice(&i_one);
    registry.addOutputDevice(&o_one);
    registry.addOutputDevice(&o_two);
    registry.addOutputDevice(&o_three);
    registry.addOutputDevice(&o_test);

    // Start the server connection in a separate thread
    std::thread manageRegistry(printOuputPrefs, std::ref(registry));
    sC.connectToServer();
    
    std::this_thread::sleep_for(std::chrono::seconds(1));
    //running = false;

    manageRegistry.join();
    return 0;
}