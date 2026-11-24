#include "database.h"
#include <iostream>
#include <string>


int main() {
    Database db;
    if (db.init()) {
        std::cout << "Database initialized" << std::endl;
        std::cout << "\n========= TEST SEARCH PREFERENCES FOR ALL DEVICES IN A HOME with home id 1 =========\n";
        // test get preference by hub

        std::vector<Database::preference> h1;
        if (db.fetchPreferencesByHome(1, h1)) { // should return 2 preferences
            for (auto& pref : h1) {
                std::cout << "\n\nPreference ID: " << pref.pref_id << "\nInput device ID: " << pref.input_id << "\nOutput device ID: " << pref.output_id << "\nLast Changed: " << pref.timestamp << std::endl;
            }
        }
        else {
            std::cout << "No preferences found for target home device" << std::endl;
        }


        std::cout << "\n========= TEST SEARCH PREFERENCES FOR ALL DEVICES IN A HUB with hub id 1 =========\n";

        // test get preference by hub
        std::vector<Database::preference> p1;
        if (db.fetchPreferencesByHub(1, p1)) { // should return 2 preferences
            for (auto& pref : p1) {
                std::cout << "\n\nPreference ID: " << pref.pref_id << "\nInput device ID: " << pref.input_id << "\nOutput device ID: " << pref.output_id << "\nLast Changed: " << pref.timestamp << std::endl;
            }
        }
        else {
            std::cout << "No preferences found for target hub device" << std::endl;
        }
        std::vector<Database::preference> p2;
        std::cout << "\n ========= TEST SEARCH PREFERENCES for DEVICE with device_id knap-00001 ========= \n";

        if (db.fetchPreferencesByInput("knap-00001", p2)) { // should return 2 preferences
            for (auto& pref : p2) {
                std::cout << "\n\nPreference ID: " << pref.pref_id << "\nInput device ID: " << pref.input_id << "\nOutput device ID: " << pref.output_id << "\nLast Changed: " << pref.timestamp << std::endl;
            }
        }
        else {
            std::cout << "No preferences found for target device" << std::endl;
        }
        std::cout << "\n ========= TEST DELETE PREFERENCE #2 (might fail if already ran) ========= \n";
        if (db.deletePreference(2)) {
            std::cout << "\nSuccessfully deleted preference";
        }
        else {
            std::cout << "\nCould not delete preference, does a preference with that id exist?";
        }


        std::cout << "\n\n== All tests done ==" << std::endl;
        db.close();
        return 0;
    }


}
