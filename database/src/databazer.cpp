#include <stdio.h>
#include <sqlite3.h>
#include <string>
#include <iostream>
#include <iostream>
#include <sqlite3.h>
#include "Database.h"

void Database::execute_SQL(std::string sqlcommand) {
    // error handling
    exit = sqlite3_exec(DB, sqlcommand.c_str(), nullptr, 0, &messaggeError); // execute command

    if (exit != SQLITE_OK) { // error handling
        std::cerr << "SQL ERROR: " << messaggeError << "\n";
        sqlite3_free(messaggeError);
    }
    else
        std::cout << "Command executed successfully" << std::endl;
}

void Database::init() {

    std::cout << "Opening database...";
    // database name
    exit = sqlite3_open((DatabasePath + DatabaseName + ".db").c_str(), &DB);
    if (exit != SQLITE_OK) {
        std::cerr << "Failed to open DB\n"; return;
    } // error handling

    // init SQL commands DO NOT TOUCH WITHOUT EXPLICIT PERMISSION!!!!
    // ADMINS
    sql = "CREATE TABLE IF NOT EXISTS ADMINS" R"( (
            user_id INT AUTO_INCREMENT PRIMARY KEY NOT NULL,
            username TEXT NOT NULL UNIQUE,
            password TEXT NOT NULL,
            home_id INT NOT NULL,
            FOREIGN KEY (home_id) REFERENCES HOMES(home_id)
); )";
    execute_SQL(sql); // execute create table admins
    // HOMES
    sql = "CREATE TABLE IF NOT EXISTS HOMES" R"( (
            home_id INT AUTO_INCREMENT PRIMARY KEY NOT NULL ,
            home_name TEXT NOT NULL UNIQUE
); )";
    execute_SQL(sql); // execute create table homes
    // HUB
    sql = "CREATE TABLE IF NOT EXISTS HUBS" R"( (
            hub_id INT AUTO_INCREMENT PRIMARY KEY NOT NULL,
            hub_ip TEXT NOT NULL,
            hub_name TEXT NOT NULL UNIQUE,
            home_id INT NOT NULL,
            FOREIGN KEY (home_id) REFERENCES HOMES(home_id)
); )";
    execute_SQL(sql); // execute create table hubs

    // DEVICES
    sql = "CREATE TABLE IF NOT EXISTS DEVICES" R"( (
            device_id INT AUTO_INCREMENT PRIMARY KEY NOT NULL,
            type TEXT NOT NULL,
            hub_id INT NOT NULL,
            device_name TEXT NOT NULL UNIQUE,
            FOREIGN KEY (hub_id) REFERENCES HUBS(hub_id)
); )";
    execute_SQL(sql); // execute create table devices

    // MEASUREMENTS(logs)
    sql = "CREATE TABLE IF NOT EXISTS MEASUREMENTS" R"( (
            measurement_id INT AUTO_INCREMENT PRIMARY KEY NOT NULL,
            device_id INT NOT NULL,
            value REAL,
            timestamp TEXT,
            FOREIGN KEY (device_id) REFERENCES DEVICES(device_id)
); )";
    execute_SQL(sql); // execute create measurements

    // PREFERENCES
    sql = "CREATE TABLE IF NOT EXISTS PREFERENCES" R"( (
            pref_id INT AUTO_INCREMENT PRIMARY KEY NOT NULL,
            input_id INT NOT NULL,
            output_id INT NOT NULL,
            timestamp TEXT,
            FOREIGN KEY (input_id) REFERENCES DEVICES(device_id),
            FOREIGN KEY (output_id) REFERENCES DEVICES(device_id)
); )";
    execute_SQL(sql); // execute create preferences




    // DO NOT TOUCH THIS WITHOUT TALKING TO EMIL OR I WILL BEAT YOU !!!!!!!!





}
void Database::close() {
    sqlite3_close(DB); // remember to close database
}

void Database::addHome(std::string home_name) {
    sql = "INSERT OR REPLACE INTO HOMES (home_name) VALUES ("
            + home_name + ");";
    execute_SQL(sql); // add home
}

void Database::addAdmin(std::string username, std::string password, int homeID) {

}
void Database::addHub(std::string hub_ip, std::string hub_name, int homeID) {

}
void Database::addDevice(std::string type, int hubID, std::string device_name) {
    sql = "INSERT OR REPLACE INTO DEVICES (type, hub_id, device_name) VALUES ("
        + type + "', "
        + std::to_string(hubID) + ", '"
        + device_name + ");";
    execute_SQL(sql); // add device, device_id automatically made and auto incremented!
}

void Database::appendMeasurement(int device_id, std::string value, std::string timestamp) {
    // insert sql formatted
    // insert or replace will either make a new one or if there already exists an entry for that existing device ID it will replace the data in it
    sql = "INSERT OR REPLACE INTO MEASUREMENTS (device_id, value, timestamp) VALUES ("
        + std::to_string(device_id) + ", "
        + value + ", '"
        + timestamp + "');";

    // SQL command execute:
    execute_SQL(sql); // run add measurement log, log id auto added and incremented
}
void Database::appendPreference(int input_id, int output_id, std::string timestamp) {

    sql = "INSERT OR REPLACE INTO PREFERENCES (input_id, outpud_id, timestamp) VALUES ("
            + std::to_string(input_id) + ", "
            + std::to_string(output_id) + ", '"
            + timestamp + "');";

    // SQL command execute:
    execute_SQL(sql); // run add measurement log, log id auto added and incremented
}

void Database::updatePreference(int pref_id, std::string input_id, std::string output_id, std::string timestamp) {
    sql = "UPDATE PREFERENCES SET input_id = '" + input_id
        + "', output_id = '" + output_id
        + "', timestamp = '" + timestamp +
        + "' WHERE pref_id = " + std::to_string(pref_id) + ";";
    execute_SQL(sql); // update preference
}


int main() {
    Database db;
    db.init();
    std::cout << "Database initialized" << std::endl;
    db.close();
    return 0;
}