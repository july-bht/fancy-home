// Data for the admin's own home: readings and devices (API-4).

#include "../../inc/api/data_api.h"

#include <cctype>
#include <string>

#include "../../inc/api_data.h"



// ============== GET /api/readings ==============

// True if text is a whole number with only digits
static bool isWholeNumber(const std::string &text) {
  if (text.empty() || text.size() > 6) { // 6 digits is more than enough (stoi cannot overflow)
    return false;
  }
  for (char c : text) {
    if (!std::isdigit(static_cast<unsigned char>(c))) {
      return false;
    }
  }
  return true;
}

// True if text looks like an ISO 8601 time: "2026-11-03T10:15:00" (19 characters)
static bool isTimestamp(const std::string &text) {
  const std::string pattern = "dddd-dd-ddTdd:dd:dd"; // d = a digit, the rest must match exactly
  if (text.size() != pattern.size()) {
    return false;
  }
  for (std::size_t i = 0; i < pattern.size(); ++i) {
    if (pattern[i] == 'd' ? !std::isdigit(static_cast<unsigned char>(text[i])) : text[i] != pattern[i]) {
      return false;
    }
  }
  return true;
}

// GET /api/readings?from=...&to=...&limit=... (API-4.1)
// The newest readings from the admin's own home, newest first.
static status_t handleGetReadings(const request_t &req, params_t) {
  // CHECK: 401 if not logged in
  const int homeId = homeFromRequest(req);
  if (homeId < 0) {
    return sendError(req, restinio::status_unauthorized(), "Ikke logget ind");
  }

  std::string from = ""; // "" = no limit
  std::string to = "";   // "" = no limit
  int limit = 100;       // The default from the API README

   restinio::query_string_params_t query = restinio::parse_query<restinio::parse_query_traits::relaxed>("");
  try {
    query = restinio::parse_query<restinio::parse_query_traits::relaxed>(req->header().query());
  } catch (const std::exception &) {
    return sendError(req, restinio::status_bad_request(), "Ugyldige parametre i adressen");
  }

  // CHECK: 400 if a parameter is wrong
  if (query.has("limit")) {
    const std::string text(query["limit"]);
    if (!isWholeNumber(text)) {
      return sendError(req, restinio::status_bad_request(), "limit skal være et helt tal");
    }
    limit = std::stoi(text);
    if (limit < 1) {
      return sendError(req, restinio::status_bad_request(), "limit skal være mindst 1");
    }
    if (limit > 1000) {
      return sendError(req, restinio::status_bad_request(), "limit må højst være 1000");
    }
  }
  if (query.has("from")) {
    from = std::string(query["from"]);
    if (!isTimestamp(from)) {
      return sendError(req, restinio::status_bad_request(), "from skal have formen 2026-11-03T10:15:00");
    }
  }
  if (query.has("to")) {
    to = std::string(query["to"]);
    if (!isTimestamp(to)) {
      return sendError(req, restinio::status_bad_request(), "to skal have formen 2026-11-03T10:15:00");
    }
  }
  if (!from.empty() && !to.empty() && from > to) { // ISO 8601 times can be compared as text
    return sendError(req, restinio::status_bad_request(), "from skal være før to");
  }

  // Get the readings and answer with a JSON list
  json list = json::array(); // [] if there are no readings
  for (const Reading &r : readingsForHome(homeId, from, to, limit)) {
    // {"deviceId": "BUTN-87EfA5ZqvJ", "value": 1.0, "timestamp": "2026-11-03T10:16:30"}
    list.push_back({{"deviceId", r.deviceId}, {"value", r.value}, {"timestamp", r.timestamp}});
  }
  return sendJson(req, restinio::status_ok(), list);
}




//============== GET /api/devices ==============

// GET /api/devices (API-4.2)
// Answers e.g. 
static status_t handleGetDevices(const request_t &req, params_t) {
  const int homeId = homeFromRequest(req);
  if (homeId < 0) {
    return sendError(req, restinio::status_unauthorized(), "Ikke logget ind");
  }

    const std::map<std::string, double> values = latestValues(homeId); // WEB-2.4

  json list = json::array();  // [] if the home has no devices
  for (const Device &d : devicesForHome(homeId)) {
    json device = {{"deviceId", d.deviceId}, {"type", d.type}, {"name", d.name}};

    // the newest value, or null if the device has never sent anything
    auto it = values.find(d.deviceId);
    if (it != values.end()) {
      device["value"] = it->second;
    } else {
      device["value"] = nullptr;
    }
    list.push_back(device);
  }
  return sendJson(req, restinio::status_ok(), list);  // <- must be here
}

//============== Routes ==============

// API-4: data for the admin's own home
void addDataRoutes(router_t &router) {  // Called once from createRouter() in http_api.cpp
  using restinio::router::none_of_methods;

  router.http_get("/api/readings", handleGetReadings); // API-4.1
  router.http_get("/api/devices", handleGetDevices);

  // Every other method on the same addresses -> 405
  router.add_handler(none_of_methods(restinio::http_method_get()), "/api/devices", methodNotAllowed);
  router.add_handler(none_of_methods(restinio::http_method_get()), "/api/readings", methodNotAllowed); // API-4.1
}