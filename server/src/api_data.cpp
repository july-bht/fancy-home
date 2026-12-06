// TEMPORARY test data, so the API can be built and tested before the database
// is ready. Same data as er-eksempeldata.md. When DB-2, DB-3 and DB-4 are done,
// each function body is replaced by a call to the database/ library.

#include "../inc/api_data.h"

#include <cctype>
#include <map>
#include <string>
#include <algorithm> // std::sort
#include <vector>

#include "../inc/db/database_worker.h"
#include "database.h"
#include "../inc/hub_connection.h" // SRV-3.2: ConnectedHubs

namespace {
Database *database = nullptr;     // Set by connectApiToDatabase() in main
DatabaseWorker *worker = nullptr; // Set by connectApiToDatabase() in main
ConnectedHubs *connectedHubs = nullptr; // SRV-3.2: set by connectApiToHubs() in main
} // namespace

// The API functions are called from the HTTP thread.
// They must not access the database directly, because the database is not thread-safe.
// Instead, they call the database thread through the DatabaseWorker class.
// The database thread is created in main() before any hub can connect, so it is safe to use it here.
void connectApiToDatabase(Database &db, DatabaseWorker &dbWorker) {
  database = &db;
  worker = &dbWorker;
}


void connectApiToHubs(ConnectedHubs &hubs) {
  connectedHubs = &hubs;
}


// HOMENAME
std::string homeName(int homeId) {
  // Fetch the home name from the database for the given homeId
  std::string name = database->getHomeName(homeId);

  // error handling for database->getHomeName
  if (name == "Error" || name == "Error not home by that name" || name == "Other SQL Error") {
    return "";
  }
  return name;
}

// DEVICES
std::vector<Device> devicesForHome(int homeId) {

  // Fetch the devices from the database for the given homeId
  std::vector<Database::device> rows;
  database->fetchDevicesByHomeID(homeId, rows);

  // Convert the database rows to the API Device struct
  std::vector<Device> result;

  // Convert the database rows to the API Device struct
  for (const Database::device &row : rows) {
    result.push_back({row.device_id, row.type, row.hub_id, row.device_name}); // SRV-3.2: {row.device_id, row.type}
  }
  return result;
}

// DEVICE READINGS
std::map<std::string, double> latestValues(int homeId) {
  std::vector<Database::Reading> rows;
  database->getReadingsByHome(homeId, rows);

  std::map<std::string, std::string> newestTime;
  std::map<std::string, double> result;

  for (const Database::Reading &row : rows) {
    // if the device_id is not in the map, or if the timestamp is newer than the one in the map, update the map and the result
    if (newestTime.count(row.device_id) == 0 || row.timestamp >= newestTime[row.device_id]) {
      newestTime[row.device_id] = row.timestamp;
      result[row.device_id] = row.value;
    }
  }
  return result;
}


// PREFERENCES
std::vector<Preference> preferencesForHome(int homeId) {
  std::vector<Database::preference> rows; // The database gives one row per link (button -> light)
  database->fetchPreferencesByHome(homeId, rows);

  // The database gives one row per link (button -> light).
  // The API wants one entry per button with all its lights.
  std::map<std::string, std::vector<std::string>>
      lightsPerButton;
  for (const Database::preference &row : rows) {
    lightsPerButton[row.input_id].push_back(row.output_id);
  }

  std::vector<Preference> result;
  for (const auto &[input, outputs] : lightsPerButton) {
    result.push_back({input, outputs});
  }
  return result;
}

void savePreference(int homeId, const std::string &input, const std::vector<std::string> &outputs) {
  (void)homeId;                          // The PUT handler has already checked that the devices are in this home
  worker->addPreference(input, outputs); // Saved by the database thread
}

bool sendPreferenceToHub(int hubId, const std::string &input, const std::vector<std::string> &outputs) {
  return connectedHubs->sendPreference(hubId, input, outputs);
}


std::vector<Reading> readingsForHome(int homeId, const std::string &from, const std::string &to, int limit){
  std::vector<Database::Reading> rows;
  database->getReadingsByHome(homeId, rows);

  std::vector<Reading> result;
    for (const Database::Reading &row : rows) {
    // ISO 8601 times can be compared as text: "2026-11-03T08..." < "2026-11-03T09..."
    if (!from.empty() && row.timestamp < from) {
      continue; // Older than from
    }
    if (!to.empty() && row.timestamp > to) {
      continue; // Newer than to
    }
    result.push_back({row.device_id, row.value, row.timestamp});
  }

  // Newest first
  std::sort(result.begin(), result.end(), [](const Reading &a, const Reading &b) {
    return a.timestamp > b.timestamp;
  });

  // At most `limit` readings
  if (static_cast<int>(result.size()) > limit) {
    result.resize(limit);
  }
  return result;
}


// LOGIN
// Checks the username and password in the database. Returns the home ID if OK, -1 if not.
int checkLogin(const std::string &username, const std::string &password) {
  return database->login(username, password);
}

// struct Admin {
//   std::string password;
//   int homeId;
// };

// // TEMPORARY
// std::map<std::string, Admin> admins = {
//     {"Bob", {"123", 1}},
//     {"test", {"test", 3}},
// };

// std::map<int, std::string> homes = {
//     {1, "Bobs lejlighed"},
//     {3, "Testhjem"},
// };

// std::map<int, std::vector<Device>> devices = {
//     {1,
//      {{"button-1", "input"},
//       {"button-2", "input"},
//       {"light-1", "output"},
//       {"light-2", "output"},
//       {"light-3", "output"}}},
//     {2, {{"button-1", "input"}, {"light-1", "output"}}},
//     {3, {{"button-1", "input"}, {"light-1", "output"}}},
// };

// // Newest first
// std::map<int, std::vector<Reading>> readings = {
//     {1,
//      {{"button-2", 1, "2026-11-04T18:02:05"},
//       {"light-3", 1, "2026-11-04T18:02:05"},
//       {"light-2", 0, "2026-11-04T08:15:41"},
//       {"button-1", 1, "2026-11-04T08:15:40"},
//       {"light-1", 0, "2026-11-04T08:15:40"},
//       {"light-2", 1, "2026-11-04T07:30:13"},
//       {"button-1", 1, "2026-11-04T07:30:12"},
//       {"light-1", 1, "2026-11-04T07:30:12"}}},
//     {2,
//      {{"light-1", 1, "2026-11-04T19:10:01"},
//       {"button-1", 1, "2026-11-04T19:10:00"}}},
//     {3, {}},
// };

// // home -> (button -> lights)
// std::map<int, std::map<std::string, std::vector<std::string>>> preferences = {
//     {1, {{"button-1", {"light-1", "light-2"}}, {"button-2", {"light-3"}}}},
//     {2, {{"button-1", {"light-1"}}}},
//     {3, {{"button-1", {"light-1"}}}},
// };

// } // namespace

// // HOMENAME
// std::string homeName(int homeId) { return homes[homeId]; }

// // DEVICES
// std::vector<Device> devicesForHome(int homeId) { return devices[homeId]; }

// // PREFERENCES
// std::vector<Preference> preferencesForHome(int homeId) {
//   std::vector<Preference> result; // The result vector that will be returned

//   for (const auto &[input, outputs] : preferences[homeId]) {
//     result.push_back({input, outputs});
//   }
//   return result;
// }
// void savePreference(int homeId, const std::string &input,
//                     const std::vector<std::string> &outputs) {
//   preferences[homeId][input] = outputs;
// }

// // READINGS
// std::vector<Reading> readingsForHome(int homeId, const std::string &from,
//                                      const std::string &to, int limit) {
//   std::vector<Reading> result;
//   for (const Reading &r : readings[homeId]) {
//     // ISO 8601 times can be compared as text: "2026-11-04T07..." <
//     // "2026-11-04T08..."
//     bool afterFrom = from.empty() || r.timestamp >= from;
//     bool beforeTo = to.empty() || r.timestamp <= to;
//     if (afterFrom && beforeTo && static_cast<int>(result.size()) < limit) {
//       result.push_back(r);
//     }
//   }
//   return result;
// }

// // LOGIN
// // Checks the username and password in the database. Returns the home ID if OK, -1 if not.
// int checkLogin(const std::string &username, const std::string &password) {
//   auto it = admins.find(username);
//   if (it == admins.end() || it->second.password != password) {
//     return -1;
//   }
//   return it->second.homeId;
// }