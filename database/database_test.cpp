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
        std::cout << "\nTEST SEARCH PREFERENCES FOR ALL DEVICES IN A HUB with hub id 1\n";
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
        std::cout << "\nTEST SEARCH PREFERENCES 1 DEVICE with device_id 1\n";

        if (db.fetchPreferencesByInput(1, p2)) { // should return 2 preferences
            for (auto& pref : p2) {
                std::cout << "\n\nPreference ID: " << pref.pref_id << "\nInput device ID: " << pref.input_id << "\nOutput device ID: " << pref.output_id << "\nLast Changed: " << pref.timestamp << std::endl;
            }
        }
        else {
            std::cout << "No preferences found for target device" << std::endl;
        }

        std::cout << "\nGet home id for hub id 1 | Home_id for hub 1: \n" << db.getHubIDbyHomeID(1);
        std::cout << "\nGet home id for hub id 2 | Home_id for hub 2: \n" << db.getHubIDbyHomeID(2);

        // test devices by home id
        std::cout << "\n\nTEST SEARCH FOR DEVICES BY HOME ID 1!\n";
        std::vector<Database::device> d1;
        if (db.fetchDevicesByHomeID(1, d1)) { // should return 2 preferences
            for (auto& dev : d1) {
                std::cout << "\n\nDevice ID: " << dev.device_id << "\nType: " << dev.type << "\n Hub ID: " << dev.hub_id << "\nDevice Name: " << dev.device_name << std::endl;
            }
        }

        std::cout << "\n\nTEST FETCH FOR ADMIN BY HOME ID 1!\n";
        Database::admin admin1 {};
        if (db.fetchAdmin(1, admin1)) { // home id = 1
            std::cout << "Admin ID: " << admin1.home_id << "\nUsername: " << admin1.username << "\nPassword: " << admin1.password << "\nCorresponding home id: " << admin1.home_id << std::endl;
        }
        else {
            std::cout << "admin for home 1 not found" << std::endl;
        }

        std::cout << "\n\nTEST LOGIN FOR DjSwaxy BY password ILoveMyDog1234 and HOME ID 1!\n";

        if (db.login("DjSwaxy", "ILoveMyDog1234", 1)) {
            std::cout << "\n\n Login for DjSwaxy successfull" << std::endl;
        }
        else {
            std::cout << "\n\nLogin for DjSwaxy failed" << std::endl;
        }
        std::cout << "\nNow trying with a wrong username\n";
        if (db.login("djmeow", "ILoveMyDog1234", 1)) {
            std::cout << "\n\n Login for djmeow successful" << std::endl;
        }
        else {
            std::cout << "\n\nLogin for djmeow failed" << std::endl;
        }


        std::cout << "\n\n== All tests done ==" << std::endl;
        db.close();
        return 0;
    }


}
