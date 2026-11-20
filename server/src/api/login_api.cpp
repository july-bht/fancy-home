// Login and logout for the web page (API-3).

#include "../../inc/api/login_api.h"

#include <string>
#include <utility>  // std::pair

#include "../../inc/api_data.h"
#include "../../inc/api/token_storage.h"

//  ========== LOGIN =====================

// POST /api/login with {"username": "...", "password": "..."} (API-3.1)
static status_t handleLogin(const request_t &req, params_t) {
  json body; // The JSON body of the request
  try {
    body = json::parse(req->body());
  } // Throws if the body is not valid JSON
  catch (const json::parse_error &) {
    return sendError(req, restinio::status_bad_request(), "Body skal være JSON");
  }
  // Both fields must be there, and they must be text.
  // The second name is the Danish word shown to the user.
  const std::pair<const char *, const char *> fields[] = {
      {"username", "brugernavn"},
      {"password", "kodeord"},
  };
  for (const auto &[field, danishName] : fields) {
    if (!body.is_object() || !body.contains(field) || !body[field].is_string()) {
      // If any field is missing or not a string, return an error
      return sendError(req, restinio::status_bad_request(),
                       std::string("Udfyld manglende felt: ") + danishName);
    }
  }

  // Check the username and password, and get the home ID if they are correct
  const int homeId = checkLogin(body["username"], body["password"]); 

  // If the login is wrong, return 401 Unauthorized
  if (homeId < 0) {
    // Do not say whether the username or the password was wrong( for security)
    return sendError(req, restinio::status_unauthorized(), "Forkert brugernavn eller kodeord");
  }

  // The token, and the home, so the web page can show its name (WEB-1.1)
  json answer = {
      {"token", createToken(homeId)},
      {"home", {{"id", homeId}, {"name", homeName(homeId)}}},
  };
  return sendJson(req, restinio::status_ok(), answer);
}

//============== LOGOUT ==============
// POST /api/logout (API-3.3)
static status_t handleLogout(const request_t &req, params_t) {
  if (homeFromRequest(req) < 0) {
    return sendError(req, restinio::status_unauthorized(), "Ikke logget ind");
  }
  removeToken(tokenFromRequest(req)); // Remove the token from the hash map, so it can no longer be used
  return sendJson(req, restinio::status_ok(), {{"status", "logget ud"}});
}

// API-3: login and logout 
void addLoginRoutes(router_t &router) { // Called once from createRouter() in http_api.cpp
  router.http_post("/api/login", handleLogin);
  router.http_post("/api/logout", handleLogout);
}
