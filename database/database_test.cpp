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

        std::cout << "Test insert Homes" << std::endl;
        // test insert of homes | STATUS: WORKS!
        db.addHome("My Cool Blue Home"); // will get id 1
        db.addHome("The other stinky Red Home"); // will get id 12
        // test add admin | STATUS: WORKS!
        std::cout << "Test insert admins:" << std::endl;
        db.addAdmin("DjSwaxy", "ILoveMyDog1234", 1);
        db.addAdmin("Pooknuckle", "PingoFarm64", 2);
        // test add hubs | STATUS: WORKS!
        std::cout << "Test add hubs" << std::endl;
        db.addHub("172.16.15.20:4000","My Cool Blue Hub", 1); // will get hub id = 1
        db.addHub("172.16.15.19:4000","My ugly Red Hub", 2); // will get hub id = 2
        // test add device | STATUS: WORKS!
        std::cout << "Test add devices" << std::endl;
        db.addDevice("Input", 1, "Knapp i stuen"); // will get device id = 1
        db.addDevice("Output", 1, "Lys i stuen"); // will get device id = 2
        db.addDevice("Output", 1, "Lys i loftet"); // will get device id = 3
        db.addDevice("Output", 2, "Altanlys"); // for hub 2
        // test add preference | STATUS: WORKS!
        std::cout << "Test add preferences" << std::endl;
        db.appendPreference(1, 2, db.getTimestampNow());
        db.appendPreference(1, 3, db.getTimestampNow());

        // test add reading(log) | STATUS: WORKS!
        std::cout << "Test add readings" << std::endl;
        db.appendReading(2, 1, db.getTimestampNow());
        db.appendReading(2, 0, db.getTimestampNow());
        db.appendReading(3, 1, db.getTimestampNow());

        // [ GETTING FUNCTIONS TEST ] Overall status: Not started yet!
        // TODO write getting functions here!
        // test get hub by id 1

        std::cout << "=== GET TESTS FROM DATABASE === \n\n";
        Database::hub h1 {};
        if (db.fetchHubByID(1, h1)) {
            std::cout << "hub ID: " <<  h1.hub_id << "\nHub ip adresss: " << h1.hub_ip << "\nHub name: " << h1.hub_name << "\nCorresponding home id: " << h1.home_id << std::endl;
        }
        else {
            std::cout << "Hub 1 not found" << std::endl;
        }
        // test get preference by hub
        std::vector<Database::preference> p1;
        if (db.fetchPreferencesByHub(1, p1)) { // should return 2 preferences
            for (auto& pref : p1) {
                std::cout << "\n\nPreference ID: " << pref.pref_id << "\nInput device ID: " << pref.input_id << "\nOutput device ID: " << pref.output_id << "\nLast Changed: " << pref.timestamp << std::endl;
            }
        }
        else {
            std::cout << "No preferences found" << std::endl;
        }


        std::cout << "All tests done" << std::endl;
        db.close();
        return 0;
    }


}
