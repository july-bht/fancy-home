// Preferences for the web page: which lights each button controls (API-5).

#include "../../inc/api/preferences_api.h"

#include <iostream>
#include <set>
#include <string>
#include <vector>

#include "../../inc/api_data.h"

//============== GET ==============

// GET /api/preferences (API-5.1)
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

    // {"input": "knap-1", "outputs": ["lys-1", "lys-2"]
    list.push_back({{"input", p.input}, {"outputs", p.outputs}});
  }
  return sendJson(req, restinio::status_ok(), list); // 200 OK
}

//============== PUT ==============
static std::string deviceType(int homeId, const std::string &deviceId) {

  // Look through all devices in this home for a matching device ID
  for (const Device &d : devicesForHome(homeId)) {
    if (d.deviceId == deviceId) { // Found the device in this home
      return d.type;              // Return the type of the device if found: "input", "output"
    }
  } // If the device is not found in this home, return an empty string
  return ""; // Not found
}

// SRV-3.2: the hub a device is connected to (0 if the device is not in this home)
static int deviceHub(int homeId, const std::string &deviceId) {
  for (const Device &d : devicesForHome(homeId)) {
    if (d.deviceId == deviceId) {
      return d.hubId;
    }
  }
  return 0;
}

// PUT /api/preferences/:input with {"outputs": ["lys-1", ...]} (API-5.2)
// Replaces the list of lights for one button.
static status_t handlePutPreference(const request_t &req, params_t params) {

  // 1. CHECK: if logged in: find the home ID from the token in the request.
  const int homeId = homeFromRequest(req);
  if (homeId < 0) {
    return sendError(req, restinio::status_unauthorized(), "Ikke logget ind");
  }

  // ============= 2. CHECK: 400 ==============
  // if the body is valid JSON with an "outputs" list of strings.
  json body; // {"outputs": [...]}?

  // Parse the request body as JSON, and catch any parse errors to return a 400 Bad Request
  try {
    body = json::parse(
        req->body()); // Throws json::parse_error if the body is not valid JSON
  } catch (const json::parse_error &) {
    return sendError(req, restinio::status_bad_request(), "Ugyldigt JSON");
  } // 400 Bad Request if the body is not valid JSON

  // check that the body aren't empty, that it has an "outputs" key, and that the value is a list
  if (!body.is_object() || !body.contains("outputs") || !body["outputs"].is_array()) {
    return sendError(req, restinio::status_bad_request(), "Body skal være som {\"outputs\": [\"lys-1\"]}");
  }

  // ============= 3. CHECK: 404 ==============
  // if :input is a button in the admin's own home?
  const std::string input(params["input"]); // The :input part of the address
  if (deviceType(homeId, input) != "input") {
    return sendError(req, restinio::status_not_found(), "Ukendt input enhed: " + input);
  }

  // ============= 4. CHECK: 400 ==============
  // if every light is an output in the home, and listed only once?

  // Prepare to check the lights in the "outputs" list by creating a new list and a set to track duplicates
  std::vector<std::string> outputs; // The new list of lights for this button
  std::set<std::string> seen;       // The lights we have already checked

  // Loop through each item in the "outputs" list from the request body
  for (const json &item : body["outputs"]) {

    // Check that the item is a string
    if (!item.is_string()) {
      return sendError(req, restinio::status_bad_request(), "outputs skal være en liste af tekst");
    }
    const std::string light = item; // Convert the JSON string to a C++ string

    // Check that the light is an output in this home
    if (deviceType(homeId, light) != "output") {
      return sendError(req, restinio::status_bad_request(), "Ukendt enhed: " + light);
    }

    // Check that the light is not listed twice
    if (!seen.insert(light).second) { // insert() gives false if it is already in the set
      return sendError(req, restinio::status_bad_request(), "Står to gange: " + light);
    }
    // If all checks passed, add the light to the outputs list
    outputs.push_back(light);
  }
  // Then save the preference and answer right away. Do not wait for the hub
  savePreference(homeId, input, outputs);

    // SRV-3.2 / NET-3.1: send the new list to the hub the button belongs to, and only that hub
  const int hubId = deviceHub(homeId, input);
  if (sendPreferenceToHub(hubId, input, outputs)) {
    std::cout << "Sent preferences for " << input << " to hub " << hubId << std::endl;
  } else {
    std::cout << "Hub " << hubId << " is not connected. The preference is only saved" << std::endl;
  }
    return sendJson(req, restinio::status_ok(), {{"input", input}, {"outputs", outputs}});
}

// API-5: preferences
void addPreferenceRoutes(router_t &router) { // Called once from createRouter() in http_api.cpp

  using restinio::router::none_of_methods; // For 405 Method Not Allowed

  // Add the GET and PUT routes for preferences
  router.http_get("/api/preferences", handleGetPreferences);
  router.http_put("/api/preferences/:input", handlePutPreference);

  // Every other method on the same addresses -> 405
  router.add_handler(none_of_methods(restinio::http_method_get()), "/api/preferences", methodNotAllowed);
  router.add_handler(none_of_methods(restinio::http_method_put()), "/api/preferences/:input", methodNotAllowed);
}