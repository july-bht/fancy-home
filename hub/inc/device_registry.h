#include "device.h"
#include <vector>

#pragma once

// The device registry class is responsible for keeping track of all the devices that are connected to the hub. 
// It allows for adding new devices, retrieving devices by their ID, and listing all devices.
class device_registry {
    public:
        void addInputDevice(input_device* dev);
        void addOutputDevice(output_device* dev);
        output_device* getOutputDeviceById(std::string id);
        input_device* getInputDeviceById(std::string id);
        void listAllDevices();
    private:
        std::vector<input_device*> input_devices_;
        std::vector<output_device*> output_devices_; 
};