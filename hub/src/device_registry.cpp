#include "../inc/device_registry.h"
#include "../inc/device.h"
#include <iostream>

// Function to add an input device to the registry
void device_registry::addInputDevice(input_device* dev) {
        input_devices_.emplace_back(dev);
}

// Function to add an output device to the registry
void device_registry::addOutputDevice(output_device* dev) {
        output_devices_.emplace_back(dev);
}

// Function to retrieve an input device by its ID from the registry
input_device* device_registry::getInputDeviceById(std::string id) {
    for (auto& i : input_devices_) {
        if (i->getId() == id) {
            return i;
        }
    }
    std::cout << "Error input-device not found" << std::endl;
    return nullptr;
}


// Function to retrieve an output device by its ID from the registry
output_device* device_registry::getOutputDeviceById(std::string id) {
    for (auto& o : output_devices_) {
        if (o->getId() == id) {
            return o;
        }
    }
    std::cout << "Error output-device not found" << std::endl;
    return nullptr;
}

// Function to list all input and output devices in the registry
void device_registry::listAllDevices() {
    std::string str;

    str += "input devices \n"; 
    for (auto& i : input_devices_) {
        str += "id: " + i->getId() + "\n";
    }
    str += "\n";
    str += "output devices \n";
    for (auto& o : output_devices_) {
        str += "id: " + o->getId() + "\n";
    }
    str += "\n";

    std::cout << str << std::endl;
}