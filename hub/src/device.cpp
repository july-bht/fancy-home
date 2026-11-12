#include "../inc/device.h"

device::device(std::string id) : id_(id) {};
std::string device::getId() {
    return id_;
}

input_device::input_device(std::string id) : device(id) {};
output_device::output_device(std::string id) : device(id) {};

void output_device::addPref(int aT, double val) {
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