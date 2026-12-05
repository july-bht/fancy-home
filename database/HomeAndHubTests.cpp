//
// Created by djswaxy on 16.11.2026.
//
#include "database.h"
#include <iostream>
#include <string>


int main() {
    Database db;
    if (db.init()) {
        std::cout << "Database initialized" << std::endl;
        std::cout << "=== GET TESTS FROM DATABASE === \n\n";

        std::cout << "\n========= TEST SEARCH FOR HOME NAME OF HOME ID 1 ========= \n";
        std::cout << "\nHome name of home id 1: \n" << db.getHomeName(1);
        std::cout << "\nHome name of home id 2: \n" << db.getHomeName(2);



        std::cout << "\n========= TEST SEARCH FOR REAL EXISTING HUB! ========= \n";


        Database::hub h1 {};
        if (db.fetchHubByID(1, h1)) {
            std::cout << "hub ID: " <<  h1.hub_id << "\nHub name: " << h1.hub_name << "\nCorresponding home id: " << h1.home_id << std::endl;
        }
        else {
            std::cout << "Hub 1 not found" << std::endl;
        }
        std::cout << "\n========= TEST SEARCH FOR NOT EXISTING HUB! ========= \n";
        if (db.fetchHubByID(25, h1)) {
            std::cout << "hub ID: " <<  h1.hub_id << "\nHub name: " << h1.hub_name << "\nCorresponding home id: " << h1.home_id << std::endl;
        }
        else {
            std::cout << "Hub not found.. continuing" << std::endl;
        }
        std::cout << "\n========= Home by hub id test ========= \n";
        std::cout << "\nGet home id for hub id 1:        " << db.getHubIDbyHomeID(1);
        std::cout << "\nGet home id for hub id 2:        " << db.getHubIDbyHomeID(2);

        // test devices by home id
        std::cout << "\n========= TEST SEARCH FOR DEVICES BY HOME ID 1! ========= \n";
        std::vector<Database::device> d1;
        if (db.fetchDevicesByHomeID(1, d1)) { // should return 2 preferences
            for (auto& dev : d1) {
                std::cout << "\n\nDevice ID: " << dev.device_id << "\nType: " << dev.type << "\n Hub ID: " << dev.hub_id << "\nDevice Name: " << dev.device_name << std::endl;
            }
        }

        std::cout << "\n\n== All tests done ==" << std::endl;
        db.close();
        return 0;
    }


}
