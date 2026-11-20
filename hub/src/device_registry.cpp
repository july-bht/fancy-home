#include "../inc/device_registry.h"
#include "../inc/device.h"
#include <iostream>

void device_registry::addInputDevice(input_device* dev) {
        input_devices_.emplace_back(dev);
}

void device_registry::addOutputDevice(output_device* dev) {
        output_devices_.emplace_back(dev);
}

input_device* device_registry::getInputDeviceById(std::string id) {
    for (auto& i : input_devices_) {
        if (i->getId() == id) {
            return i;
        }
    }
    std::cout << "Error device not found" << std::endl;
    return nullptr;
}


output_device* device_registry::getOutputDeviceById(std::string id) {
    for (auto& o : output_devices_) {
        if (o->getId() == id) {
            return o;
        }
    }
    std::cout << "Error device not found" << std::endl;
    return nullptr;
}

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