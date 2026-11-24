#ifndef DEVICE_REGISTRY_H
#define DEVICE_REGISTRY_H

#include "device.h"
#include <vector>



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

#endif