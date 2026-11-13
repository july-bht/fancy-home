#include <stdio.h>
#include <sqlite3.h>
#include <string>
#include <iostream>
#include "database.h"
#include <ctime>
#include <vector>
void Database::addHome(std::string home_name) {
    sql = "INSERT INTO HOMES (home_name) VALUES ('" + home_name + "');";
    execute_SQL(sql);
}
void Database::addHub(std::string hub_name, int home_id) {
    sql = "INSERT INTO HUBS (hub_name, home_id) VALUES ('"
          + hub_name + "', "
          + std::to_string(home_id) + ");";

    execute_SQL(sql); // add a hub
}


bool Database::fetchHubByID(int hub_id, hub& hub) {
    sqlite3_stmt* stmt; // prepared statement object
    const char* sql = "SELECT hub_name, home_id FROM HUBS WHERE hub_id = ?;"; // ? is for hub_id

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, hub_id); // 1 is first ?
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