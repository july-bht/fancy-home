#include <stdio.h>
#include <sqlite3.h>
#include <string>
#include <iostream>
#include "database.h"
#include <ctime>
#include <vector>

// structs to store output data from queries
typedef std::basic_string <unsigned char> ustring; //bitchass type fordi c++ sql er IRRITERENDE MED STOR I
//

bool Database::opendatabase(std::string path) {
    int rc = sqlite3_open_v2(path.c_str(), &DB, SQLITE_OPEN_READWRITE, nullptr);

    if (rc != SQLITE_OK) {
        std::cerr << "Cannot open database: " << sqlite3_errmsg(DB) << std::endl;
        // SQLite still allocates a handle on error, so it must be closed
        sqlite3_close(DB);
        return false;
    }
    std::cout << "\nSuccessfully opened existing database!" << std::endl;
    return true;
}

bool Database::execute_SQL(std::string sqlcommand) {
    // defined locally in function
    char* messaggeError = nullptr;
    // error handling
    int exit = sqlite3_exec(DB, sqlcommand.c_str(), nullptr, 0, &messaggeError); // execute command

    if (exit != SQLITE_OK) { // error handling
        std::cerr << "SQL ERROR: " << messaggeError << "\n";
        sqlite3_free(messaggeError);
        return false;
    }
    else {
        std::cout << "Command executed successfully" << std::endl;
        return true;
    }

}

bool Database::init() {

    std::cout << "Opening database...";

    // database name

    // beautiful beautiful read write protection already implemented by the sqlite library!! :D safe for multi thread access.
    int exit = sqlite3_open_v2((DatabasePath + DatabaseName + ".db").c_str(), &DB, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX, nullptr);

    if (exit != SQLITE_OK) { // error handling
        std::cerr << "Failed to open DB\n";
        return false;
    }
    execute_SQL("PRAGMA foreign_keys = on;"); // execute sql has error handling for all sql commands in it's function
    sqlite3_busy_timeout(DB, 5000); // lock time for database, should finish within
    execute_SQL("PRAGMA journal_mode = WAL;"); // enable wal mode so writes doesnt get lost
    // https://www.sqlite.org/wal.html

    // init SQL commands DO NOT TOUCH WITHOUT EXPLICIT PERMISSION!!!!
    // ADMINS
    std::string sql = "CREATE TABLE IF NOT EXISTS ADMINS" R"( (
            admin_id INTEGER PRIMARY KEY,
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
            hub_name TEXT NOT NULL UNIQUE,
            home_id INT NOT NULL,
            FOREIGN KEY (home_id) REFERENCES HOMES(home_id)
); )";
    execute_SQL(sql); // execute create table hubs

    // DEVICES with unique rule (note device name not unique because two homes should be able to have to devices with same name
    sql = "CREATE TABLE IF NOT EXISTS DEVICES" R"( (
            device_id TEXT PRIMARY KEY UNIQUE,
            type TEXT NOT NULL CHECK (type IN ('input', 'output')),
            hub_id INT NOT NULL,
            device_name TEXT NOT NULL,
            UNIQUE(hub_id, device_id),
            FOREIGN KEY (hub_id) REFERENCES HUBS(hub_id)
); )";
    execute_SQL(sql); // execute create table devices

    // READINGS(logs)
    sql = "CREATE TABLE IF NOT EXISTS READINGS" R"( (
            reading_id INTEGER PRIMARY KEY,
            device_id TEXT NOT NULL,
            value REAL,
            timestamp TEXT NOT NULL,
            FOREIGN KEY (device_id) REFERENCES DEVICES(device_id)
); )";
    execute_SQL(sql); // execute create readings

    // PREFERENCES with unique rule so only 1 combo
    sql = "CREATE TABLE IF NOT EXISTS PREFERENCES" R"( (
            pref_id INTEGER PRIMARY KEY,
            input_id TEXT NOT NULL,
            output_id TEXT NOT NULL,
            timestamp TEXT NOT NULL,
            UNIQUE (input_id, output_id),
            FOREIGN KEY (input_id) REFERENCES DEVICES(device_id),
            FOREIGN KEY (output_id) REFERENCES DEVICES(device_id)
); )";
    execute_SQL(sql); // execute create preferences

    // DO NOT TOUCH THIS WITHOUT TALKING TO EMIL OR I WILL BEAT YOU !!!!!!!!
    return true;
}

// close function database
void Database::close() {
    sqlite3_close(DB); // remember to close database
}



bool Database::addAdmin(std::string username, std::string password, int homeID) {
    std::string sql = "INSERT INTO ADMINS (username, password, home_id) VALUES ('"
          + username + "', '"
          + password + "', "
          + std::to_string(homeID) + ");";
    // add admin
    if (execute_SQL(sql)) {// bool function so will return true if executes correctly
        return true;
    }
    else {
        return false;
    }
}

bool Database::addDevice(std::string device_id , std::string type, int hub_id, std::string device_name) {
    std::string sql = "INSERT INTO DEVICES (device_id, type, hub_id, device_name) VALUES ('"
      + device_id + "', '"
      + type + "', "
      + std::to_string(hub_id) + ", '"
      + device_name + "');";
    // add device
    if (execute_SQL(sql)) {// bool function so will return true if executes correctly
        return true;
    }
    else {
        return false;
    }
}



// returns ISO timestamp formatted as string
std::string Database::getTimestampNow() {
    std::time_t now = std::time(nullptr); // get time now
    std::tm* now_tm = std::localtime(&now); // shift as local time
    char buf[20]; // make output buffer
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", now_tm); // convert it to string
    return std::string(buf);
}



