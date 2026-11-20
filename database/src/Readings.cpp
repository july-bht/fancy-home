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

// get function for readings and able to sort by time


