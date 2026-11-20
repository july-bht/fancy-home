// TEMPORARY test data, so the API can be built and tested before the database
// is ready. Same data as er-eksempeldata.md. When DB-2, DB-3 and DB-4 are done,
// each function body is replaced by a call to the database/ library.

#include "../inc/api_data.h"

#include <map>
#include <cctype>
#include <string>

namespace {

struct Admin {
  std::string password;
  int homeId;
};

// TEMPORARY
std::map<std::string, Admin> admins = {
    {"Bob", {"123", 1}},
    {"test", {"test", 3}},
};

std::map<int, std::string> homes = {
    {1, "Bobs lejlighed"},
    {3, "Testhjem"},
};

std::map<int, std::vector<Device>> devices = {
    {1,
     {{"button-1", "input"},
      {"button-2", "input"},
      {"light-1", "output"},
      {"light-2", "output"},
      {"light-3", "output"}}},
    {2, {{"button-1", "input"}, {"light-1", "output"}}},
    {3, {{"button-1", "input"}, {"light-1", "output"}}},
};

// Newest first
std::map<int, std::vector<Reading>> readings = {
    {1,
     {{"button-2", 1, "2026-11-04T18:02:05"},
      {"light-3", 1, "2026-11-04T18:02:05"},
      {"light-2", 0, "2026-11-04T08:15:41"},
      {"button-1", 1, "2026-11-04T08:15:40"},
      {"light-1", 0, "2026-11-04T08:15:40"},
      {"light-2", 1, "2026-11-04T07:30:13"},
      {"button-1", 1, "2026-11-04T07:30:12"},
      {"light-1", 1, "2026-11-04T07:30:12"}}},
    {2,
     {{"light-1", 1, "2026-11-04T19:10:01"},
      {"button-1", 1, "2026-11-04T19:10:00"}}},
    {3, {}},
};

// home -> (button -> lights)
std::map<int, std::map<std::string, std::vector<std::string>>> preferences = {
    {1, {{"button-1", {"light-1", "light-2"}}, {"button-2", {"light-3"}}}},
    {2, {{"button-1", {"light-1"}}}},
    {3, {{"button-1", {"light-1"}}}},
};

} // namespace

// HOMENAME
std::string homeName(int homeId) { return homes[homeId]; }

// DEVICES
std::vector<Device> devicesForHome(int homeId) { return devices[homeId]; }

// PREFERENCES
std::vector<Preference> preferencesForHome(int homeId) {
  std::vector<Preference> result; // The result vector that will be returned
  
  for (const auto &[input, outputs] : preferences[homeId]) {
    result.push_back({input, outputs});
  }
  return result;
}
void savePreference(int homeId, const std::string &input,
                    const std::vector<std::string> &outputs) {
  preferences[homeId][input] = outputs;
}

// READINGS
std::vector<Reading> readingsForHome(int homeId, const std::string &from,
                                     const std::string &to, int limit) {
  std::vector<Reading> result;
  for (const Reading &r : readings[homeId]) {
    // ISO 8601 times can be compared as text: "2026-11-04T07..." <
    // "2026-11-04T08..."
    bool afterFrom = from.empty() || r.timestamp >= from;
    bool beforeTo = to.empty() || r.timestamp <= to;
    if (afterFrom && beforeTo && static_cast<int>(result.size()) < limit) {
      result.push_back(r);
    }
  }
  return result;
}

// LOGIN
// Checks the username and password in the database. Returns the home ID if OK, -1 if not.
int checkLogin(const std::string &username, const std::string &password) { 
  auto it = admins.find(username);
  if (it == admins.end() || it->second.password != password) {
    return -1;
  }
  return it->second.homeId;
}