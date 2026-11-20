#ifndef DEVICE_SETUP_H
#define DEVICE_SETUP_H

#include <string>

// Reads the serial number of the Pi from /proc/cpuinfo
std::string getHardwareID();

// Writes a 15-character device ID: prefix padded with '-' + 10 characters
// hashed from the serial number
void setDeviceID(const std::string &hardwareID, const std::string &prefix, char (&outID)[16]);

#endif // DEVICE_SETUP_H