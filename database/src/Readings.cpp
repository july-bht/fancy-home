#include <stdio.h>
#include <sqlite3.h>
#include <string>
#include <iostream>
#include "database.h"
#include <ctime>
#include <vector>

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

// get function for readings and able to sort by time


