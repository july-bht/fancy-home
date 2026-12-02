//
// Created by djswaxy on 02.12.2026.
//
#include <stdio.h>
#include <sqlite3.h>
#include <string>
#include <iostream>
#include "database.h"
#include <ctime>
#include <vector>


int main() {
    Database db;
    if (db.init()) {
        std::cout << "Database initialized" << std::endl;

        std::cout << "\n========= TEST SEARCH FOR READINGS OF HOME ID 1 ========= \n";
        std::vector<Database::Reading> readings1;

        if (db.getReadingsByHome(1, readings1)) { // should return 2 preferences
            for (auto& r : readings1) {
                std::cout << "\n\nDevice ID: " << r.device_id << "\nValue recorded ID: " << r.value << "\nLast Changed: " << r.timestamp << std::endl;
            }
        }
        else {
            std::cout << "No readings found for target home" << std::endl;
        }

        std::cout << "\n========= TEST SEARCH FOR READINGS OF HOME ID 2 ========= \n";
        std::vector<Database::Reading> readings2;
        if (db.getReadingsByHome(2, readings2)) { // should return 2 preferences
            for (auto& r : readings2) {
                std::cout << "\n\nDevice ID: " << r.device_id << "\nValue recorded ID: " << r.value << "\nLast Changed: " << r.timestamp << std::endl;
            }
        }
        else {
            std::cout << "No readings found for target home" << std::endl;
        }





        return 0;
    }
}