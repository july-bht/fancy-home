#ifndef DEVICE_REGISTRY_H
#define DEVICE_REGISTRY_H

#include "device.h"
#include <vector>



class device_registry {
    public:
        void addInputDevice(Input_device* dev);
        void addOutputDevice(Output_device* dev);
        Output_device* getOutputDeviceById(std::string id);
        Input_device* getInputDeviceById(std::string id);
        void listAllDevices();
    private:
        std::vector<Input_device*> input_devices_;
        std::vector<Output_device*> output_devices_; 
};

#endif