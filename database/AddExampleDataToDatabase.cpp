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
        db.addAdmin("Bob", "123", 1);
        db.addAdmin("Alice", "123", 2);
        // test add hubs | STATUS: WORKS!
        std::cout << "Test add hubs" << std::endl;
        db.addHub("My Cool Blue Hub", 1); // will get hub id = 1
        db.addHub("My ugly Red Hub", 2); // will get hub id = 2
        // test add device | STATUS: WORKS!
        std::cout << "Test add devices" << std::endl;
        db.addDevice("knap-00001","input", 1, "Knapp i stuen"); // will get device id = 1
        db.addDevice("knap-00002","input", 2, "Knapp i stuen"); // will get device id = 1
        db.addDevice("lys-00001","output", 1, "Lys i stuen"); // will get device id = 2
        db.addDevice("lys-00002","output", 1, "Lys i loftet"); // will get device id = 3
        db.addDevice("lys-00003","output", 2, "Altanlys"); // for hub 2
                db.addDevice("knap-00002","input", 2, "Knapp i stuen"); // for hub 2
        // test add preference | STATUS: WORKS!
        std::cout << "Test add preferences" << std::endl;
        db.appendPreference("knap-00001", "lys-00001", db.getTimestampNow());
        db.appendPreference("knap-00001", "lys-00002", db.getTimestampNow());
        db.appendPreference("knap-00002", "lys-00002", db.getTimestampNow());
                db.appendPreference("knap-00002", "lys-00003", db.getTimestampNow()); // both on hub 2

        // test add reading(log) | STATUS: WORKS!
        std::cout << "Test add readings" << std::endl;
        db.appendReading("lys-00002", 1, db.getTimestampNow());
        db.appendReading("lys-00002", 0, db.getTimestampNow());
        db.appendReading("lys-00003", 1, db.getTimestampNow());
    }

}