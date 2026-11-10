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

bool Database::execute_SQL(std::string sqlcommand) {
    // error handling
    exit = sqlite3_exec(DB, sqlcommand.c_str(), nullptr, 0, &messaggeError); // execute command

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
    exit = sqlite3_open((DatabasePath + DatabaseName + ".db").c_str(), &DB);
    execute_SQL("PRAGMA foreign_keys = on;");
    if (exit != SQLITE_OK) {
        std::cerr << "Failed to open DB\n";
        return false;
    } // error handling

    // init SQL commands DO NOT TOUCH WITHOUT EXPLICIT PERMISSION!!!!
    // ADMINS
    sql = "CREATE TABLE IF NOT EXISTS ADMINS" R"( (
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




    return true;
}
void Database::close() {
    sqlite3_close(DB); // remember to close database
}

void Database::addHome(std::string home_name) {
    sql = "INSERT INTO HOMES (home_name) VALUES ('" + home_name + "');";
    execute_SQL(sql);
}

void Database::addAdmin(std::string username, std::string password, int homeID) {
    sql = "INSERT INTO ADMINS (username, password, home_id) VALUES ('"
          + username + "', '"
          + password + "', "
          + std::to_string(homeID) + ");";

    execute_SQL(sql); // add an admin
}
void Database::addHub(std::string hub_ip, std::string hub_name, int home_id) {
    sql = "INSERT INTO HUBS (hub_ip, hub_name, home_id) VALUES ('"
          + hub_ip + "', '"
          + hub_name + "', "
          + std::to_string(home_id) + ");";

    execute_SQL(sql); // add a hub
}

void Database::addDevice(std::string type, int hub_id, std::string device_name) {
    sql = "INSERT INTO DEVICES (type, hub_id, device_name) VALUES ('"
          + type + "', "
          + std::to_string(hub_id) + ", '"
          + device_name + "');";
    execute_SQL(sql); // add a device
}

void Database::appendPreference(int input_id, int output_id, std::string timestamp) {

    sql = "INSERT INTO PREFERENCES (input_id, output_id, timestamp) VALUES ("
            + std::to_string(input_id) + ", "
            + std::to_string(output_id) + ", '"
            + timestamp + "');";

    // SQL command execute:
    execute_SQL(sql); // run add measurement log, log id auto added and incremented
}
void Database::appendReading(int device_id, float value, std::string timestamp) {
    // insert sql formatted
    // insert or replace will either make a new one or if there already exists an entry for that existing device ID it will replace the data in it
    sql = "INSERT INTO READINGS (device_id, value, timestamp) VALUES ("
        + std::to_string(device_id) + ", "
        + std::to_string(value) + ", '"
        + timestamp + "');";

    // SQL command execute:
    execute_SQL(sql); // run add measurement log, log id auto added and incremented
}


void Database::updatePreference(int pref_id, int input_id, int output_id, std::string timestamp) {
    // todo write sql
    execute_SQL(sql); // update preference
}

std::string Database::getTimestampNow() {
    std::time_t now = std::time(nullptr); // get time now
    std::tm* now_tm = std::localtime(&now); // shift as local time
    char buf[20]; // make output buffer
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", now_tm); // convert it to string
    return std::string(buf);
}


bool Database::fetchHubByID(int hub_id, hub& hub) {
    sqlite3_stmt* stmt; // prepared statement object
    const char* sql = "SELECT hub_ip, hub_name, home_id FROM HUBS WHERE hub_id = ?;"; // ? is for hub_id

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, hub_id); // 1 is first ?
    int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) { // if it finds something by the id
        // set struct information
        hub.hub_id = hub_id; // hub id will just be the one we search for
        hub.hub_ip = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0))); // change to string
        hub.hub_name = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1))); // change to string
        hub.home_id = sqlite3_column_int(stmt, 2); // home id is in column 2

        sqlite3_finalize(stmt); // close the execution
        return true; // found
    }
    else if (rc == SQLITE_DONE) { // didnt find element
        sqlite3_finalize(stmt); // close the execution
        return false; // not found :(
    }
    else {
        sqlite3_finalize(stmt); // close the execution
        return false; // some other error, note that it will be printed in the console
    }
}
bool Database::fetchPreferencesByHub(int hub_id, std::vector<preference>& out) {
    sqlite3_stmt* stmt; // prepared statement object
    const char* sql = "SELECT pref_id, input_id, output_id, timestamp FROM PREFERENCES WHERE input_id IN(SELECT device_id FROM DEVICES WHERE hub_id = ?); "; // ? is for hub_id

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, hub_id); // 1 is first ?
    int rc;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) { // if it finds something by the id
        // set struct information
        out.push_back(
            preference{
            sqlite3_column_int(stmt, 0),
            sqlite3_column_int(stmt, 1),
            sqlite3_column_int(stmt, 2),
            std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)))}
            );

    }
    sqlite3_finalize(stmt); // close the execution
    return rc == SQLITE_DONE; // false if error true if all good :)
}
