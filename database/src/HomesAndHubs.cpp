#include <stdio.h>
#include <sqlite3.h>
#include <string>
#include <iostream>
#include "database.h"
#include <ctime>
#include <vector>
#include <stdio.h>
#include <sqlite3.h>
#include <string>
#include <iostream>
#include "database.h"
#include <ctime>
#include <vector>
bool Database::addHome(std::string home_name) {
    std::string sql = "INSERT INTO HOMES (home_name) VALUES ('" + home_name + "');";

    return execute_SQL(sql); // bool function so will return true if executes correctly


}
bool Database::addHub(std::string hub_name, int home_id) {
    std::string sql = "INSERT INTO HUBS (hub_name, home_id) VALUES ('"
          + hub_name + "', "
          + std::to_string(home_id) + ");";
    // add hub
    return execute_SQL(sql); // bool function so will return true if executes correctly

}


bool Database::fetchHubByID(int hub_id, hub& hub) {
    sqlite3_stmt* stmt; // prepared statement object
    const char* sql = "SELECT hub_name, home_id FROM HUBS WHERE hub_id = ?;"; // ? is for hub_id

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, hub_id); // binds the int hub_id to the ? in the prepared statement.
    int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) { // if it finds something by the id
        // set struct information
        hub.hub_id = hub_id; // hub id will just be the one we search for
        hub.hub_name = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0))); // change to string
        hub.home_id = sqlite3_column_int(stmt, 1); // home id is in column 2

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
int Database::getHubIDbyHomeID(int home_id) { //shorthand function to quickly get hub id from home id without parsing struct!
    sqlite3_stmt* stmt; // prepared statement object
    const char* sql = "SELECT hub_id FROM HUBS WHERE home_id = ?;"; // ? is for hub_id

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return -1;
    }

    sqlite3_bind_int(stmt, 1, home_id); // binds the int hub_id to the ? in the prepared statement.
    int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) { // if it finds something by the id
        int hub_id = sqlite3_column_int(stmt, 0);

        sqlite3_finalize(stmt); // close the execution
        return hub_id; // found
    }
    else if (rc == SQLITE_DONE) { // didnt find element
        sqlite3_finalize(stmt); // close the execution
        return -1; // not found :(
    }
    else {
        sqlite3_finalize(stmt); // close the execution
        return -1; // some other error, note that it will be printed in the console
    }
}

bool Database::fetchDevicesByHomeID(int home_id, std::vector<device>& out) {
    sqlite3_stmt* stmt; // prepared statement object

    // join call to get devices by hub for a home (where hub belongs to that home)
    const char* sql =
    "SELECT d.device_id, d.type, d.hub_id, d.device_name "
    "FROM DEVICES d "
    "JOIN HUBS h ON d.hub_id = h.hub_id "
    "WHERE h.home_id = ?;";

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, home_id); // binds the int hub_id to the ? in the prepared statement.
    int rc;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) { // if it finds something by the id
        // set struct information
        out.push_back(
            device{
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0))),
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1))),
            sqlite3_column_int(stmt, 2),
            std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)))}
            );

    }
    sqlite3_finalize(stmt); // close the execution
    return rc == SQLITE_DONE; // false if error true if all good :)
}

std::string Database::getHomeName(int home_id) {
    sqlite3_stmt* stmt; // prepared statement object

    const char* sql = "SELECT home_name FROM HOMES WHERE home_id = ?;";
    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return "Error";
    }
    sqlite3_bind_int(stmt, 1, home_id); // binds the int home id to the ? in the prepared statement.
    int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) { // if it finds something by the id
        std::string home_name = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)));

        sqlite3_finalize(stmt); // close the execution
        return home_name; // found
    }
    else if (rc == SQLITE_DONE) { // didnt find element
        sqlite3_finalize(stmt); // close the execution
        return "Error not home by that name"; // not found :(
    }
    else {
        sqlite3_finalize(stmt); // close the execution
        return "Other SQL Error"; // some other error, note that it will be printed in the console
    }

}


bool Database::fetchAdmin(std::string username, admin& admins) {
    sqlite3_stmt* stmt; // prepared statement object
    const char* sql = "SELECT admin_id, username, password, home_id FROM ADMINS WHERE username = ?;"; // ? is for home_id

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, username.c_str(),-1,SQLITE_TRANSIENT); // sets the ? stmt as variable // binds the int home_id to the ? in the prepared statement.
    int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) { // if it finds something by the id
        // set struct information
        admins.admin_id = sqlite3_column_int(stmt, 0);
        admins.username = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        admins.password = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));// change to string
        admins.home_id = sqlite3_column_int(stmt, 3); // home id is just home id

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

int Database::login(std::string username, std::string password) {
    admin tmp {};
    // if no admins initialized
    if (!fetchAdmin(username, tmp)) return -1;
    if (tmp.username == username && tmp.password == password) {
        return tmp.home_id;
    }
    // if no matching username with right passwd and home id
    std::cerr << "\nNo username with that password!";
    return -1;
}