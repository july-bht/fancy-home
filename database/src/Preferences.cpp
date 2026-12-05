#include <stdio.h>
#include <sqlite3.h>
#include <string>
#include <iostream>
#include "database.h"
#include <ctime>
#include <vector>
bool Database::appendPreference(std::string input_id, std::string output_id, std::string timestamp) {

    sqlite3_stmt* stmt;
    const char* sql =
    "INSERT INTO PREFERENCES (input_id, output_id, timestamp) "
    "VALUES (?, ?, ?) "
    "ON CONFLICT(input_id, output_id) DO UPDATE SET "
    "timestamp = excluded.timestamp;";

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Prepare failed: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, input_id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, output_id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, timestamp.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::cerr << "Insert failed: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }

    // execute sq command
    sqlite3_finalize(stmt);
    return true;

}

bool Database::fetchPreferencesByHub(int hub_id, std::vector<preference>& out) {
    sqlite3_stmt* stmt; // prepared statement object
    const char* sql =
    "SELECT p.pref_id, p.input_id, p.output_id, p.timestamp "
    "FROM PREFERENCES p "
    "JOIN DEVICES d ON p.input_id = d.device_id "
    "WHERE d.hub_id = ?;";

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
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1))),
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2))),
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)))
            }
            );

    }
    sqlite3_finalize(stmt); // close the execution
    return rc == SQLITE_DONE; // false if error true if all good :)
}
bool Database::fetchPreferencesByHome(int home_id, std::vector<preference>& out) {
    sqlite3_stmt* stmt; // prepared statement object
    const char* sql =
         "SELECT p.pref_id, p.input_id, p.output_id, p.timestamp "
         "FROM PREFERENCES p "
         "JOIN DEVICES d ON p.input_id = d.device_id "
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
            preference{
            sqlite3_column_int(stmt, 0),
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1))),
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2))),
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)))
            }
            );

    }
    sqlite3_finalize(stmt); // close the execution
    return rc == SQLITE_DONE; // false if error true if all good :)
}
bool Database::fetchPreferencesByInput(std::string input_id, std::vector<preference> &out) {
    sqlite3_stmt* stmt; // prepared statement object
    const char* sql = "SELECT pref_id, input_id, output_id, timestamp FROM PREFERENCES WHERE input_id = ?; "; // ? is for input id

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }
    // -1 for the whole string length
    sqlite3_bind_text(stmt, 1, input_id.c_str(),-1,SQLITE_TRANSIENT); // sets the ? stmt as variable
    int rc;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) { // if it finds something by the id
        // set struct information
        out.push_back(
            preference{
                sqlite3_column_int(stmt, 0),
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1))),
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2))),
                std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)))}
            );

    }
    sqlite3_finalize(stmt); // close the execution
    return rc == SQLITE_DONE; // false if error true if all good :)
}

bool Database::deletePreference(int pref_id) {
    sqlite3_stmt* stmt; // prepared statement object
    const char* sql = "DELETE FROM PREFERENCES WHERE pref_id = ?; "; // ? is for input id
    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) { // prepare statement same as exec but better!
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(DB) << std::endl;
        return false;
    }
    sqlite3_bind_int(stmt, 1, pref_id); // sets the ? stmt as variable
    int rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        std::cerr << "Failed to execute statement: " << sqlite3_errmsg(DB) << std::endl;
    }
    if (sqlite3_changes(DB) == 0) {
        std::cerr << "Preference ID " << pref_id << " does not exist." << std::endl;
        return false;
    }

    sqlite3_finalize(stmt);
    return rc == SQLITE_DONE;
}
