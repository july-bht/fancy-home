#include "../inc/device.h"
#include <iostream>

// Constructor for the base device class, initializes the device ID
device::device(std::string id) : id_(id) {};
std::string device::getId() {
    return id_;
}

// Constructor for the input_device class, initializes the device ID
input_device::input_device(std::string id) : device(id) {};
output_device::output_device(std::string id) : device(id) {};

// Default constructors for input_device and output_device, initializes the device ID to an empty string
input_device::input_device() : device("") {};
output_device::output_device() : device("") {};

// Function to add preferences for the output_device, including activation time and value
void output_device::addPref(int aT, double val) {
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
output_device::preferences output_device::getPref() {
    return pref_;
}

// Function to add an output device preference to the input_device
void input_device::addPref(output_device& outDev) {
    pref_.output_devices.push_back(&outDev);
}

// Function to retrieve the preferences of the input_device 
input_device::preferences input_device::getPref() {
    return pref_;
}