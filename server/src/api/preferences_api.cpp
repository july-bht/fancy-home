// Preferences for the web page: which lights each button controls (API-5).

#include "../../inc/api/preferences_api.h"

#include <set>
#include <string>
#include <vector>

#include "../../inc/api_data.h"

//============== GET ==============

// GET /api/preferences (API-5.1)
// Answers e.g. [{"input": "knap-1", "outputs": ["lys-1", "lys-2"]}]
static status_t handleGetPreferences(const request_t &req, params_t) {
  // Find the home ID from the token in the request.
  const int homeId = homeFromRequest(req);
  // If the token is missing or invalid, return -1.
  if (homeId < 0) {
    return sendError(req, restinio::status_unauthorized(), "Ikke logget ind");
  }
  // Build a JSON list of the preferences for this home.
  json list = json::array(); // [] if the home has no preferences(epty list)

  // Add each preference for this home to the list
  for (const Preference &p : preferencesForHome(homeId)) {
    list.push_back(
        {{"input", p.input},
         {"outputs",
          p.outputs}}); // {"input": "knap-1", "outputs": ["lys-1", "lys-2"]
  }
  return sendJson(req, restinio::status_ok(), list); // 200 OK
}

//============== PUT ==============

// Returns the type of a device in the home: "input", "output",
// or "" if the device does not exist in this home (SRV-3.1)
static std::string deviceType(int homeId, const std::string &deviceId) {
  // Look through all devices in this home for a matching device ID
  for (const Device &d : devicesForHome(homeId)) {
    if (d.deviceId == deviceId) { // Found the device in this home
      return d.type;              // Return the type of the device if found
    }
  }
  return ""; // Not found
}

// PUT /api/preferences/:input with {"outputs": ["lys-1", ...]} (API-5.2)
// Replaces the list of lights for one button.
static status_t handlePutPreference(const request_t &req, params_t params) {

  // 1. First check if logged in: find the home ID from the token in the
  // request.
  const int homeId = homeFromRequest(req);
  if (homeId < 0) {
    return sendError(req, restinio::status_unauthorized(), "Ikke logget ind");
  }

  // 2. Then check if the body is valid JSON with an "outputs" list of strings.
  json body; // {"outputs": [...]}? (400)
  try {
    body = json::parse(
        req->body()); // Throws json::parse_error if the body is not valid JSON
  } catch (const json::parse_error &) {
    return sendError(req, restinio::status_bad_request(), "Ugyldigt JSON");
  } // 400 Bad Request if the body is not valid JSON

  // check that the body aren't empty, that it has an "outputs" key, and that
  // the value is a list
  if (!body.is_object() || !body.contains("outputs") ||
      !body["outputs"].is_array()) {
    return sendError(req, restinio::status_bad_request(), "Body skal være som {\"outputs\": [\"lys-1\"]}");
  }

  // 3. And checkking if :input is a button in the admin's own home? (404,
  // SRV-3.1)
  const std::string input(params["input"]); // The :input part of the address
  if (deviceType(homeId, input) != "input") {
    return sendError(req, restinio::status_not_found(), "Ukendt input enhed: " + input);
  }

  // 4. Checkking if every light is an output in the home, and listed only once?
  // (400, SRV-3.1)
  std::vector<std::string> outputs;
  std::set<std::string> seen; // The lights we have already checked
  for (const json &item : body["outputs"]) {
    if (!item.is_string()) {
      return sendError(req, restinio::status_bad_request(), "outputs skal være en liste af tekst");
    }
    const std::string light = item;
    if (deviceType(homeId, light) != "output") {
      return sendError(req, restinio::status_bad_request(), "Ukendt enhed: " + light);
    }
    if (!seen.insert(light)
             .second) { // insert() gives false if it is already in the set
      return sendError(req, restinio::status_bad_request(), "Står to gange: " + light);
    }
    outputs.push_back(light);
  }

  // 5. Lastly, save the preference and answer right away. Do not wait for the
  // hub (NFR-1, API-5.3)
  savePreference(homeId, input, outputs);
  // SRV-3.2 / NET-3.1: send the new list to the hub here

  return sendJson(req, restinio::status_ok(), {{"input", input}, {"outputs", outputs}});
}

//============== 405 ==============

// Answers 405 when the address exists but the method is wrong (API-1.2)
static status_t methodNotAllowed(const request_t &req, params_t) {
  return sendError(req, restinio::status_method_not_allowed(), "Metoden er ikke tilladt");
}

// API-5: preferences
void addPreferenceRoutes(
    router_t &router) { // Called once from createRouter() in http_api.cpp
  using restinio::router::none_of_methods;

  router.http_get("/api/preferences", handleGetPreferences);
  router.http_put("/api/preferences/:input", handlePutPreference);

  // Every other method on the same addresses -> 405
  router.add_handler(none_of_methods(restinio::http_method_get()), "/api/preferences", methodNotAllowed);
  router.add_handler(none_of_methods(restinio::http_method_put()), "/api/preferences/:input", methodNotAllowed);
}