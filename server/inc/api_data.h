// The data the API needs. The API only calls these functions,
// so it does not care whether the data comes from test data or from SQLite.

#ifndef API_DATA_H
#define API_DATA_H

#include <string>
#include <vector>
#include <map>

// Forward declarations to avoid including the full headers
class Database;       // database/inc/database.h
class DatabaseWorker; // server/inc/db/database_worker.h
struct ConnectedHubs; // server/inc/hub_connection.h

// Reads go straight to the database. Writes go through the database thread
void connectApiToDatabase(Database &db, DatabaseWorker &worker);

// SRV-3.2: the API sends new preferences to the hubs in this list
void connectApiToHubs(ConnectedHubs &hubs);

// The name of a home, e.g. "Bobs apartment" (DB-2.1)
std::string homeName(int homeId);

//=====================DEVICES=====================
// A device defined in a home, e.g. a button or a light (DB-1.1)
struct Device {
  std::string deviceId; // e.g. "light-1"
  std::string type;     // "input" or "output"
  int hubId = 0;        // SRV-3.2: the hub the device is connected to
  std::string name;
};

// A vector of all devices in one home (DB-2.4)
std::vector<Device> devicesForHome(int homeId);

// a device reading, e.g. a button press or a light turning on/off
std::map<std::string, double> latestValues(int homeId); // deviceId -> value, e.g. {"button-1": 1, "light-1": 0}

//================================================

//=====================PREFERENCES=====================
// A preference
struct Preference {
  std::string input;                // the button, e.g. "button-1"
  std::vector<std::string> outputs; // the lights it controls
};

// All button -> lights links in one home (DB-4.2)
std::vector<Preference> preferencesForHome(int homeId);

// Replaces the list of lights for one button (DB-4.1).
// The caller must check that the devices exist first (SRV-3.1).
void savePreference(int homeId, const std::string &input, const std::vector<std::string> &outputs);

bool sendPreferenceToHub(int hubId, const std::string &input, const std::vector<std::string> &outputs);
//================================================

//=====================READINGS=====================
// A reading from a device
struct Reading {
  std::string deviceId;  // e.g. "button-1"
  double value;          // button: 1 = pressed. light: 1 = on, 0 = off
  std::string timestamp; // ISO 8601, e.g. "2026-11-04T07:30:12"
};

// The newest readings from one home, newest first, at most `limit` (DB-3.2).
// `from` and `to` are ISO 8601 times. An empty string means "no limit".
std::vector<Reading> readingsForHome(int homeId, const std::string &from, const std::string &to, int limit);
//================================================

//=====================LOGIN=====================
// login data for a user
// Returns the home ID if username and password are correct, otherwise -1 (DB-2.3)
int checkLogin(const std::string &username, const std::string &password);
//================================================

#endif