#include "../inc/device_registry.h"
#include "../inc/device.h"
#include <iostream>
#include <memory> // Include memory for std::unique_ptr

// Function to add an input device to the registry
// void device_registry::addInputDevice(Input_device* dev) {
//         input_devices_.emplace_back(dev);
        
// }
Input_device* device_registry::addInputDevice(const std::string& id) {
    input_devices_.push_back(std::make_unique<Input_device>(id));
    return input_devices_.back().get();
}

// Function to add an output device to the registry
// void device_registry::addOutputDevice(Output_device* dev) {
//         output_devices_.emplace_back(dev);
// }
Output_device* device_registry::addOutputDevice(const std::string& id) {
    output_devices_.push_back(std::make_unique<Output_device>(id));
    return output_devices_.back().get();
}

// Function to retrieve an input device by its ID from the registry
Input_device* device_registry::getInputDeviceById(std::string id) {
    for (auto& i : input_devices_) {
        if (i->getId() == id) {
            return i.get(); // Return the raw pointer from the unique_ptr
        }
    }
    std::cout << "Error input-device not found" << std::endl;
    return nullptr;
}


// Function to retrieve an output device by its ID from the registry
Output_device* device_registry::getOutputDeviceById(std::string id) {
    for (auto& o : output_devices_) {
        if (o->getId() == id) {
            return o.get(); // Return the raw pointer from the unique_ptr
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