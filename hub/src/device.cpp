#include "../inc/device.h"
#include <iostream>

// Constructor for the base device class, initializes the device ID
Device::Device(std::string id) : id_(id) {};
std::string Device::getId() {
    return id_;
}

// Constructor for the input_device class, initializes the device ID
Input_device::Input_device(std::string id) : Device(id) {};
Output_device::Output_device(std::string id) : Device(id) {};

// Default constructors for input_device and output_device, initializes the device ID to an empty string
Input_device::Input_device() : Device("") {};
Output_device::Output_device() : Device("") {};

// Function to add preferences for the output_device, including activation time and value
void Output_device::addPref(int aT, double val) {
    if (aT < 0) {
        std::cout << "Error aT must be a positive integer" << "\n";
        return;
    }
    if( val < 0 || val > 1) {
        std::cout << "Error val must be a positive double between 0 and 1" << "\n";
        return;
    }

    pref_.activationTime = aT;
    pref_.value = val;
}

// Function to retrieve the preferences of the output_device
Output_device::preferences Output_device::getPref() {
    return pref_;
}

// Function to add an output device preference to the input_device
void Input_device::addPref(Output_device& outDev) {
    pref_.output_devices.push_back(&outDev);
}

// Function to retrieve the preferences of the input_device 
Input_device::preferences Input_device::getPref() {
    return pref_;
}

void Input_device::clearPrefs() {
    pref_.output_devices.clear();
}