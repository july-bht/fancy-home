#include "../inc/preferences.h"
#include <cstdint>


// standard values in constructor
PreferenceManager::PreferenceManager() : auto_turn_off(60), light_brightness(100) {
    loadPrefFile();
};

// Getfunctions
uint8_t getBrightness() const {
    return light_brightness;
}
uint8_t getAutoTurnOff() const {
    return auto_turn_off;
}

void preferenceManager::setPref(std::string pref) {
    preferences = pref;
}

    // Update prefrences
void preferenceManager::updatePref(const PreferencePayload& newPref) {
    auto_turn_off = newPref.auto_turn_off;
    light_brightness = newPref.light_brightness;
    // eventuel for loop i struct for at tjekke alle værdier
    

    // Saving the prefrences after update
    savePref();
}

void PreferenceManager::savePref() {
    std::ofstream file(filepath, std::ios::binary);
        if (file.is_open()) {
        file.write(reinterpret_cast<const char*>)
        file.close()}
    } else {
     std::cerr << "Prefrence error: couldn't save to (filepath)";
    }
    
}

void PreferenceManager::loadPrefFile() {
    /*std::ifstream file(filepath);
    if (file.is_open()) {
        file.read();
        file.close();
    } else {
        std::cerr << "Prfrence error: No previous prefs found";
        getLightBrightness();
        getAutoTurnOff();
    }
    */
}