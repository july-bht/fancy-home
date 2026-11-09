#include "device.h"

Device::Device(int id, std::string name, int at, int val) : device_id(id), device_name(name), activationTime(at), value(val) {}

void Device::setValue(int newValue){
    value = newValue;
}