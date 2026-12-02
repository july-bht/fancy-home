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
        //std::cout << "test_o_live activation time: " << test_o.activationTime << "\n";
        //std::cout << "test_o_live value: " << test_o.value << "\n";

        // Live data from registry
                 
        auto test_i = registry.getInputDeviceById("BTN--87EfA5ZqvJ")->getPref();
        //auto test_2 = registry.getOutputDeviceById("output-10000000")->getPref();

        //std::cout << test_1.output_devices.size();
        //std::cout << "test_2_live activation time: " << test_2.activationTime << "\n";
        //std::cout << "test_2_live value: " << test_2.value << "\n";
        if (test_i.output_devices.size() > 0) {
            for (const auto& ids : test_i.output_devices) {
                std::cout <<  "live connected output devices time_1: " << ids->getId() << "\n";
            }
        } else {
            std::cout << "no output device connected \n";
        } 
        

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

    /*// Test output devices
    char id_o_test[16] = "LGHT-J03Z1GIrfc";
    char id_o_test1[16] = "LGHT-1000000001";
    char id_o_test2[16] = "LGHT-1000000002";
    char id_o_test3[16] = "LGHT-3000030003";
    char id_o_test4[16] = "LGHT-2000020002";
    char id_o_testhub2[16] = "LGHT-5555555555";

    // Test input devices
    char id_i_test[16] = "BTN--87EfA5ZqvJ";
    char id_i_test1[16] = "BTN--1000000001";
    char id_i_test2[16] = "BTN--1000000002";
    char id_i_testhub2[16] = "BTN--5555555555";
    

    // Hub only information - hub knows these devices thorugh UDP with IO    
    output_device o_test{id_o_test};
    output_device o_test1{id_o_test1};
    output_device o_test2{id_o_test2};
    output_device o_test3{id_o_test3};
    output_device o_test4{id_o_test4};

    output_device o_testhub2{id_o_testhub2};

    input_device i_test{id_i_test};
    input_device i_test1{id_i_test1};
    input_device i_test2{id_i_test2};

    input_device i_testhub2{id_i_testhub2};
    
    registry.addOutputDevice(&o_test); 
    registry.addOutputDevice(&o_test1);
    registry.addOutputDevice(&o_test2);
    registry.addOutputDevice(&o_test3);
    registry.addOutputDevice(&o_test4);

    registry.addOutputDevice(&o_testhub2);

    registry.addInputDevice(&i_test);
    registry.addInputDevice(&i_test1);
    registry.addInputDevice(&i_test2);

    registry.addInputDevice(&i_testhub2);*/

    // Start the server connection in a separate thread
    std::thread manageRegistry(printOuputPrefs, std::ref(registry));
    sC.connectToServer();
    
    std::this_thread::sleep_for(std::chrono::seconds(20));
    running = false;

    manageRegistry.join();
    return 0;
}
