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
        
        // hardcoded device ids
        // buttons
        db.addDevice("BUTN-87EfA5ZqvJ", "input", 1, "Knap i stuen");
        db.addDevice("BUTN-6Hyw1jrugZ", "input", 1, "Knap i gangen");
        db.addDevice("BUTN-J03Z1GIrfc", "input", 1, "Knap i køkkenet");
        // lights
        db.addDevice("LGHT-87EfA5ZqvJ", "output", 1, "Lys i stuen");
        db.addDevice("LGHT-6Hyw1jrugZ", "output", 1, "Lys i gangen");
        db.addDevice("LGHT-J03Z1GIrfc", "output", 1, "Lys i køkkenet");
        // displays
        db.addDevice("DISP-87EfA5ZqvJ", "output", 1, "Display i stuen");
        db.addDevice("DISP-6Hyw1jrugZ", "output", 1, "Display i gangen");
        db.addDevice("DISP-J03Z1GIrfc", "output", 1, "Display i køkkenet");
        // temperature sensors
        db.addDevice("TEMP-87EfA5ZqvJ", "input", 1, "Temperatur sensor i stuen");
        db.addDevice("TEMP-6Hyw1jrugZ", "input", 1, "Temperatur sensor i gangen");
        db.addDevice("TEMP-J03Z1GIrfc", "input", 1, "Temperatur sensor i køkkenet");




        // test add preference | STATUS: WORKS!
        std::cout << "Test add preferences" << std::endl;
        db.appendPreference("knap-00001", "lys-00001", db.getTimestampNow());
        db.appendPreference("knap-00001", "lys-00002", db.getTimestampNow());
        db.appendPreference("knap-00002", "lys-00003", db.getTimestampNow());

        // test add reading(log) | STATUS: WORKS!
        std::cout << "Test add readings" << std::endl;
        db.appendReading("lys-00002", 1, db.getTimestampNow());
        db.appendReading("lys-00002", 0, db.getTimestampNow());
        db.appendReading("lys-00003", 1, db.getTimestampNow());
    }

}