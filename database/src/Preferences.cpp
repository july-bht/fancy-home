#include <stdio.h>
#include <sqlite3.h>
#include <string>
#include <iostream>
#include "database.h"
#include <ctime>
#include <vector>
void Database::appendPreference(int input_id, int output_id, std::string timestamp) {

    sql = "INSERT INTO PREFERENCES (input_id, output_id, timestamp) VALUES ("
            + std::to_string(input_id) + ", "
            + std::to_string(output_id) + ", '"
            + timestamp + "');";

    // SQL command execute:
    execute_SQL(sql); // run add measurement log, log id auto added and incremented
}

bool Database::fetchPreferencesByHub(int hub_id, std::vector<preference>& out) {
    sqlite3_stmt* stmt; // prepared statement object
    const char* sql = "SELECT pref_id, input_id, output_id, timestamp FROM PREFERENCES WHERE input_id IN(SELECT device_id FROM DEVICES WHERE hub_id = ?); "; // ? is for hub_id

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, hub_id); // sets the ? stmt as variable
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

bool Database::fetchPreferencesByInput(int input_id, std::vector<preference> &out) {
    sqlite3_stmt* stmt; // prepared statement object
    const char* sql = "SELECT pref_id, input_id, output_id, timestamp FROM PREFERENCES WHERE input_id = ?; "; // ? is for input id

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, input_id); // sets the ? stmt as variable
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
