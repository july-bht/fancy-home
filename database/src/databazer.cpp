#include <stdio.h>
#include <sqlite3.h>
#include <string>
#include <iostream>
#include "Database.h"
#include <ctime>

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
            user_id INTEGER PRIMARY KEY,
            username TEXT NOT NULL UNIQUE,
            password TEXT NOT NULL,
            home_id INT NOT NULL,
            FOREIGN KEY (home_id) REFERENCES HOMES(home_id)
); )";
    execute_SQL(sql); // execute create table admins
    // HOMES
    sql = "CREATE TABLE IF NOT EXISTS HOMES" R"( (
            home_id INTEGER PRIMARY KEY,
            home_name TEXT NOT NULL UNIQUE
); )";
    execute_SQL(sql); // execute create table homes
    // HUBS
    sql = "CREATE TABLE IF NOT EXISTS HUBS" R"( (
            hub_id INTEGER PRIMARY KEY,
            hub_ip TEXT NOT NULL,
            hub_name TEXT NOT NULL UNIQUE,
            home_id INT NOT NULL,
            FOREIGN KEY (home_id) REFERENCES HOMES(home_id)
); )";
    execute_SQL(sql); // execute create table hubs

    // DEVICES with unique rule
    sql = "CREATE TABLE IF NOT EXISTS DEVICES" R"( (
            device_id INTEGER PRIMARY KEY,
            type TEXT NOT NULL,
            hub_id INT NOT NULL,
            device_name TEXT NOT NULL UNIQUE,
            UNIQUE(hub_id, device_name),
            FOREIGN KEY (hub_id) REFERENCES HUBS(hub_id)
); )";
    execute_SQL(sql); // execute create table devices

    // READINGS(logs)
    sql = "CREATE TABLE IF NOT EXISTS READINGS" R"( (
            reading_id INTEGER PRIMARY KEY,
            device_id INT NOT NULL,
            value REAL,
            timestamp TEXT,
            FOREIGN KEY (device_id) REFERENCES DEVICES(device_id)
); )";
    execute_SQL(sql); // execute create readings

    // PREFERENCES with unique rule so only 1 combo
    sql = "CREATE TABLE IF NOT EXISTS PREFERENCES" R"( (
            pref_id INTEGER PRIMARY KEY,
            input_id INT NOT NULL,
            output_id INT NOT NULL,
            timestamp TEXT,
            UNIQUE (input_id, output_id),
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
    sql = "INSERT OR REPLACE INTO HOMES (home_name) VALUES ('" + home_name + "');";
    execute_SQL(sql);
}

void Database::addAdmin(std::string username, std::string password, int homeID) {
    sql = "INSERT OR REPLACE INTO ADMINS (username, password, home_id) VALUES ('"
          + username + "', '"
          + password + "', "
          + std::to_string(homeID) + ");";

    execute_SQL(sql); // add an admin
}
void Database::addHub(std::string hub_ip, std::string hub_name, int home_id) {
    sql = "INSERT OR REPLACE INTO HUBS (hub_ip, hub_name, home_id) VALUES ('"
          + hub_ip + "', '"
          + hub_name + "', "
          + std::to_string(home_id) + ");";

    execute_SQL(sql); // add a hub
}

void Database::addDevice(std::string type, int hub_id, std::string device_name) {
    sql = "INSERT OR REPLACE INTO DEVICES (type, hub_id, device_name) VALUES ('"
          + type + "', "
          + std::to_string(hub_id) + ", '"
          + device_name + "');";
    execute_SQL(sql); // add a device
}

void Database::appendPreference(int input_id, int output_id, std::string timestamp) {

    sql = "INSERT OR REPLACE INTO PREFERENCES (input_id, output_id, timestamp) VALUES ("
            + std::to_string(input_id) + ", "
            + std::to_string(output_id) + ", '"
            + timestamp + "');";

    // SQL command execute:
    execute_SQL(sql); // run add measurement log, log id auto added and incremented
}
void Database::appendReading(int device_id, float value, std::string timestamp) {
    // insert sql formatted
    // insert or replace will either make a new one or if there already exists an entry for that existing device ID it will replace the data in it
    sql = "INSERT OR REPLACE INTO READINGS (device_id, value, timestamp) VALUES ("
        + std::to_string(device_id) + ", "
        + std::to_string(value) + ", '"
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

std::string Database::getTimestampNow() {
    std::time_t now = std::time(nullptr); // get time now
    std::tm* now_tm = std::localtime(&now); // shift as local time
    char buf[20]; // make output buffer
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", now_tm); // convert it to string
    return std::string(buf);
}



int main() {
    Database db;
    db.init();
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
    db.addDevice("Output", 2, "Lys i loftet"); // will get device id = 3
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

    std::cout << "All tests done" << std::endl;
    db.close();
    return 0;
}
