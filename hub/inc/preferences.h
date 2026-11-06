#ifndef PREFRENCES_H
#define PREFRENCES_H
#include <iostream>
#include <cstdint>
#include <string>
#include <fstream>

class PreferenceManager {
    private:
        uint8_t auto_turn_off;
        uint8_t light_brightness;
        const std::string filepath = "preferences.txt"; // prefrence file on RPi SD-card
        PreferencePayload preferences;

    public:
        //Constructor 
        PreferenceManager();

        // Get functions
        std::string getPref() const;
        void setPref(std::string pref);
        uint8_t getBrightness() const;
        uint8_t getAutoTurnOff() const;

        // Function to update, save and load the prefrences
        void updatePref(const PreferencePayload& newPref);
        void savePref();
        void loadPrefFile();
}

#endif