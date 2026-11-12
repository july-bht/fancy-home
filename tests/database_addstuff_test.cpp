//
// Created by djswaxy on 11.11.2026.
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
        db.addHub("My Cool Blue Hub", 1); // will get hub id = 1
        db.addHub("My ugly Red Hub", 2); // will get hub id = 2
        // test add device | STATUS: WORKS!
        std::cout << "Test add devices" << std::endl;
        db.addDevice("input", 1, "Knapp i stuen"); // will get device id = 1
        db.addDevice("output", 1, "Lys i stuen"); // will get device id = 2
        db.addDevice("Output", 1, "Lys i loftet"); // will get device id = 3
        db.addDevice("output", 2, "Altanlys"); // for hub 2
        // test add preference | STATUS: WORKS!
        std::cout << "Test add preferences" << std::endl;
        db.appendPreference(1, 2, db.getTimestampNow());
        db.appendPreference(1, 3, db.getTimestampNow());

        // test add reading(log) | STATUS: WORKS!
        std::cout << "Test add readings" << std::endl;
        db.appendReading(2, 1, db.getTimestampNow());
        db.appendReading(2, 0, db.getTimestampNow());
        db.appendReading(3, 1, db.getTimestampNow());
    }

}
