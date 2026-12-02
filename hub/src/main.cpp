#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

#include "../inc/udp_listener.h"
#include "../inc/server_connection.h"

// Global atomic variable to control the running state of the registry printer
std::atomic<bool> running = true;

// Function to print the output preferences of devices in the registry
void printOuputPrefs(device_registry& registry) {
    while (running) {
        // Devices are learned over UDP, so they may not exist yet
        Input_device *input = registry.getInputDeviceById("input-100000000");
        Output_device *output = registry.getOutputDeviceById("output-10000000");

        if (output != nullptr) {
            auto test_2 = output->getPref();
            std::cout << "test_2_live activation time: " << test_2.activationTime << "\n";
            std::cout << "test_2_live value: " << test_2.value << "\n";
        }
        if (input != nullptr) {
            auto test_1 = input->getPref();
            if (test_1.output_devices.size() > 0) {
                for (const auto& ids : test_1.output_devices) {
                    std::cout << "live connected output devices time_1: " << ids->getId() << "\n";
                }
            }
        } else {
            std::cout << "no output device connected \n";
        }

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

int main(int argc, char *argv[])
{
    const std::string serverAddress = (argc > 1) ? argv[1] : "server.local";
    std::cout << "Starting hub, server: " << serverAddress << std::endl;

    device_registry registry{};

    // The UDP listener learns devices as they send hello and events
    UdpListener listener{registry};
    if (!listener.start())
    {
        std::cerr << "Failed to start UDP listener\n";
        return 1;
    }

    // The server connection pulls preferences from the central server
    std::string serverIp = "100.87.113.44"; 
    serverConnection sC{registry, serverIp};
    std::thread serverThread(runServer, std::ref(sC));

    std::thread manageRegistry(printOuputPrefs, std::ref(registry));

    std::cout << "Hub started. Press Enter to stop...\n";
    std::cin.get();

    running = false;
    manageRegistry.join();
    serverThread.join();
    listener.stop();
    std::cout << "Hub stopped.\n";
    return 0;
}