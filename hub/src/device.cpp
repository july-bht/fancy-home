#include "../inc/device.h"
#include <iostream>

device::device(std::string id) : id_(id) {};
std::string device::getId() {
    return id_;
}


input_device::input_device(std::string id) : device(id) {};
output_device::output_device(std::string id) : device(id) {};

input_device::input_device() : device("") {};
output_device::output_device() : device("") {};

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

output_device::preferences output_device::getPref() {
    return pref_;
}

void input_device::addPref(output_device& outDev) {
    pref_.output_devices.push_back(&outDev);
}

input_device::preferences input_device::getPref() {
    return pref_;
}