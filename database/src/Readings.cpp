#include <stdio.h>
#include <sqlite3.h>
#include <string>
#include <iostream>
#include "database.h"
#include <ctime>
#include <vector>

bool Database::appendReading(std::string device_id, float value, std::string timestamp) {
    sqlite3_stmt* stmt;
    const char* sql = "INSERT INTO READINGS (device_id, value, timestamp) VALUES (?, ?, ?);";

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Prepare failed: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }
    // setting of the variables to the ? marks
    sqlite3_bind_text(stmt, 1, device_id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 2, value);
    sqlite3_bind_text(stmt, 3, timestamp.c_str(), -1, SQLITE_TRANSIENT);

    // execute sql command
    if (sqlite3_step(stmt) != SQLITE_DONE) { // error handling
        std::cerr << "append reading failed: Error " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }

    // finalize execute sql command
    sqlite3_finalize(stmt);
    return true;
}

bool Database::getReadingsByHome(int home_id, std::vector<Database::Reading>& out) {

    sqlite3_stmt* stmt; // prepared statement object
    const char* sql =
         "SELECT r.device_id, r.value, r.timestamp "
         "FROM READINGS r "
         "JOIN DEVICES d ON r.device_id = d.device_id "
         "JOIN HUBS h ON d.hub_id = h.hub_id "
         "WHERE h.home_id = ?;"; // ? is for home_id

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }
    sqlite3_bind_int(stmt, 1, home_id); // sets the ? stmt as variable
    int rc;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) { // if it finds something by the id
        // set struct information
        out.push_back(
            Reading{
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0))),
                sqlite3_column_double(stmt, 1),
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2))),
            }
            );

    }
    sqlite3_finalize(stmt); // close the execution
    return true;
}

// get function for readings and able to sort by time


