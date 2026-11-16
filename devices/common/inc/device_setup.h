#ifndef DEVICES_DEVICE_SETUP_H
#define DEVICES_DEVICE_SETUP_H

#include <string>

std::string getHardwareID();

void setDeviceID(const std::string& hardwareID, const std::string& prefix, char (&outID)[16]);

#endif