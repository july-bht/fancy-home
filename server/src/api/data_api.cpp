// Data for the admin's own home: readings and devices (API-4).

#include "../../inc/api/data_api.h"

#include <cctype>
#include <string>

#include "../../inc/api_data.h"

//============== GET /api/devices ==============

// GET /api/devices (API-4.2)
// Answers e.g. 
static status_t handleGetDevices(const request_t &req, params_t) {
  const int homeId = homeFromRequest(req);
  if (homeId < 0) {
    return sendError(req, restinio::status_unauthorized(), "Ikke logget ind");
  }

  json list = json::array();  // [] if the home has no devices
  for (const Device &d : devicesForHome(homeId)) {
    // [{"deviceId": "button-1", "type": "input"}]
    list.push_back({{"deviceId", d.deviceId}, {"type", d.type}});
  }
  return sendJson(req, restinio::status_ok(), list);
}

//============== Routes ==============

// API-4: data for the admin's own home
void addDataRoutes(router_t &router) {  // Called once from createRouter() in http_api.cpp
  using restinio::router::none_of_methods;

  router.http_get("/api/devices", handleGetDevices);

  // Every other method on the same addresses -> 405
  router.add_handler(none_of_methods(restinio::http_method_get()), "/api/devices", methodNotAllowed);
}