#include "device_setup.h"
#include <fstream>
#include <iostream>
#include <string>
#include <cstdint>

std::string getHardwareID() {
    std::ifstream cpuinfo("/proc/cpuinfo");
    std::string line;

    if (!cpuinfo.is_open()) {
        std::cerr << "Failed to open /proc/cpuinfo\n";
        return "";
    }

    while (std::getline(cpuinfo, line)) {
        if (line.find("Serial") == 0) { // Check if the line starts with "Serial"
            size_t pos = line.find(":");
            if (pos != std::string::npos) {
                // Remove leading and trailing whitespace from the serial number
                std::string serial = line.substr(pos + 1);
                size_t first = serial.find_first_not_of(" \t");
                size_t last = serial.find_last_not_of(" \t");
                if (first != std::string::npos && last != std::string::npos) {
                    return serial.substr(first, last - first + 1);
                }
            }
        }
    }
    return ""; // Return an empty string if the serial number is not found
}

void setDeviceID(const std::string& hardwareID, const std::string prefix, char (&outID)[16]) {
    if (hardwareID.empty()) {
        std::cerr << "Hardware ID is empty. Cannot set device ID.\n";
        return;
    }

    if (prefix.length() > 4) { // Check if the prefix is longer than 4 characters
        std::cerr << "Prefix is too long. It should be at most 5 characters.\n";
        return;
    }

    for (int i = 0; i < 5; ++i) {
        if (prefix[i] != '\0') {
            outID[i] = prefix[i];
        } else{
            outID[i] = '-';
        }
    }

    // BASE62 encoding of the hash of the hardware ID to fill the remaining 10 characters

    uint64_t hash = 14695981039346656037ULL; // FNV-1a 64-bit hash
    for (char c : hardwareID) {
        hash ^= static_cast<uint64_t>(c); // XOR with the byte
        hash *= 1099511628211ULL; // Multiply by the FNV prime
    }

    constexpr char charset[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const size_t base = sizeof(charset) - 1; // Exclude the null terminator = 62

    for (int i = 5; i < 15; ++i) {
        outID[i] = charset[hash % base];
        hash = (hash / base) ^ (hash >> 13); // Mix the hash for better distribution
    }

    outID[15] = '\0'; // Null-terminate the string
}

int main() {
    std::string hardwareID = getHardwareID();
    std::cout << "Hardware ID: " << hardwareID << std::endl;

    char deviceID[16] = {};
    char prefix[5] = "knap";
    setDeviceID(hardwareID, prefix, deviceID);
    std::cout << "Device ID: " << deviceID << std::endl;

    return 0;
}