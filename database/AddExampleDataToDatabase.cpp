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
        db.addDevice("BTN--87EfA5ZqvJ","input", 1, "Knapp i stuen"); // will get device id = 1
        db.addDevice("LGHT-J03Z1GIrfc","output", 1, "Lys i stuen"); // will get device id = 2
    
        // test add preference | STATUS: WORKS!
        std::cout << "Test add preferences" << std::endl;
        db.appendPreference("BTN--87EfA5ZqvJ", "LGHT-J03Z1GIrfc", db.getTimestampNow());
    
    }

}
