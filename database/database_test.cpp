//
// Created by emilo on 08/11/2026.
//
#include "database.h"
#include <iostream>
#include <string>


int main() {
    Database db;
    if (db.init()) {
        std::cout << "Database initialized" << std::endl;

            // [ ADDING FUNCTIONS TEST ] Overall status: Works!
        // [ GETTING FUNCTIONS TEST ] Overall status: Not started yet!
        // TODO write getting functions here!
        // test get hub by id 1

        std::cout << "=== GET TESTS FROM DATABASE === \n\n";

        std::cout << "\nTEST SEARCH FOR REAL EXISTING HUB!\n";

        Database::hub h1 {};
        if (db.fetchHubByID(1, h1)) {
            std::cout << "hub ID: " <<  h1.hub_id << "\nHub name: " << h1.hub_name << "\nCorresponding home id: " << h1.home_id << std::endl;
        }
        else {
            std::cout << "Hub 1 not found" << std::endl;
        }
        std::cout << "\nTEST SEARCH FOR NOT EXISTING HUB!\n";
        if (db.fetchHubByID(25, h1)) {
            std::cout << "hub ID: " <<  h1.hub_id << "\nHub name: " << h1.hub_name << "\nCorresponding home id: " << h1.home_id << std::endl;
        }
        else {
            std::cout << "Hub not found.. continuing" << std::endl;
        }

        // test get preference by hub
        std::vector<Database::preference> p1;
        if (db.fetchPreferencesByHub(1, p1)) { // should return 2 preferences
            for (auto& pref : p1) {
                std::cout << "\n\nPreference ID: " << pref.pref_id << "\nInput device ID: " << pref.input_id << "\nOutput device ID: " << pref.output_id << "\nLast Changed: " << pref.timestamp << std::endl;
            }
        }
        else {
            std::cout << "No preferences found for target input device" << std::endl;
        }


        std::cout << "All tests done" << std::endl;
        db.close();
        return 0;
    }


}
