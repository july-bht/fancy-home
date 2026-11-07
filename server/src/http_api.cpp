// The HTTP part of the server, built with RESTinio (KNP lesson 10).

#include "../inc/http_api.h"

#include <restinio/all.hpp>
#include <nlohmann/json.hpp>

#include <iostream>
#include <set>
#include <string>
#include <vector>

#include "../../config/web_server_config.h" 
#include "../inc/api_data.h"
#include "../inc/api_error.h"
#include "../inc/token_storage.h"

// RESTinio types used a lot, so they are given shorter names
using json = nlohmann::json;
using router_t = restinio::router::express_router_t<>; // The router decides which function answers which address
using request_t = restinio::request_handle_t;
using status_t = restinio::request_handling_status_t;
using params_t = restinio::router::route_params_t;

// Sends a JSON body with the given status code
static status_t sendJson(const request_t &req, restinio::http_status_line_t status, const json &body) {
  return req->create_response(status)
      .append_header(restinio::http_field::content_type, "application/json") 
      .set_body(body.dump()) // message body
      .done(); // send the response
}

// Sends an error in the shared format {"error": "..."} (API-1.2)
static status_t sendError(const request_t &req, restinio::http_status_line_t status, const std::string &message) {
  return req->create_response(status)
      .append_header(restinio::http_field::content_type, "application/json")
      .set_body(errorJson(message))
      .done();
}

// Returns the token from "Authorization: Bearer <token>" ("" if there is none)
static std::string tokenFromRequest(const request_t &req) {
  const std::string header = req->header().get_field_or("Authorization", ""); // Get the Authorization header, or "" if it is missing
  const std::string prefix = "Bearer "; // The prefix for the Authorization header
  return header.rfind(prefix, 0) == 0 ? header.substr(prefix.size()) : ""; // If the header starts with "Bearer ", return the rest of the string. Otherwise, return "".
}

// Finds the home for the request's token.
// Returns -1 if the header is missing or the token is unknown (API-3.2).
static int homeFromRequest(const request_t &req) {
  const std::string token = tokenFromRequest(req);
  return token.empty() ? -1 : findHome(token);
}

// Sends one file from the web folder with the right Content-Type (API-2.2).
// Answers 404 if the file does not exist.
static restinio::request_handling_status_t // Returns the status of the response

// sends the file with the given content type, or 404 if the file does not exist
sendWebFile(const restinio::request_handle_t &req, const std::string &fileName, const char *contentType) {
  // Open the file FIRST. sendfile() throws if the file cannot be opened.
  // (A request can only get one response, so we must know the file exists
  // before we start building the 200 response.)
  try {
    auto file = restinio::sendfile(std::string(config::WEB_FOLDER) + fileName);

    return req->create_response()
        .append_header(restinio::http_field::content_type, contentType)
        .set_body(std::move(file))
        .done();
  } catch (const std::exception &) {
    return req->create_response(restinio::status_not_found())
        .append_header(restinio::http_field::content_type, "application/json")
        .set_body(errorJson("File not found: " + fileName))
        .done();
  }
}

// API-3
//  ========== LOGIN =====================

// POST /api/login with {"username": "...", "password": "..."} (API-3.1)
static status_t handleLogin(const request_t &req, params_t) {
  json body; // The JSON body of the request
  try {
    body = json::parse(req->body());
  } // Throws if the body is not valid JSON
  catch (const json::parse_error &) {
    return sendError(req, restinio::status_bad_request(), "Body must be JSON");
  }
  // Both fields must be there, and they must be text
  for (const char *field :
       {"username", "password"}) { // iterates over the two field names
    if (!body.is_object() || !body.contains(field) ||
        !body[field].is_string()) {
      // If any field is missing or not a string, return an error
      return sendError(req, restinio::status_bad_request(),
                       std::string("Missing field: ") + field);
    }
  }

  // Varables for the username and password
  const int homeId =
      checkLogin(body["username"],
                 body["password"]); // uses checkLogin() from api_data.cpp to
                                    // check the login (database simulation)

  // If the login is wrong, return 401 Unauthorized
  if (homeId < 0) {
    // Do not say whether the username or the password was wrong(security)
    return sendError(req, restinio::status_unauthorized(),
                     "Wrong username or password");
  }

  // The token, and the home, so the web page can show its name (WEB-1.1)
  json answer = {
      {"token", createToken(homeId)},
      {"home", {{"id", homeId}, {"name", homeName(homeId)}}},
  };
  return sendJson(req, restinio::status_ok(), answer);
}
//===========================

//============== LOGOUT ==============
// POST /api/logout (API-3.3)
static status_t handleLogout(const request_t &req, params_t) {
  if (homeFromRequest(req) < 0) {
    return sendError(req, restinio::status_unauthorized(), "Not logged in");
  }
  removeToken(tokenFromRequest(req));
  return sendJson(req, restinio::status_ok(), {{"status", "logged out"}});
}
//===========================

// Builds the router: which function answers which request
static std::unique_ptr<router_t> createRouter() {
  auto router = std::make_unique<router_t>();

  // API-2.2: the web page and its two files
  router->http_get("/", [](auto req, auto) {
    return sendWebFile(req, "index.html", "text/html; charset=utf-8");
  });
  router->http_get("/style.css", [](auto req, auto) {
    return sendWebFile(req, "style.css", "text/css; charset=utf-8");
  });
  router->http_get("/app.js", [](auto req, auto) {
    return sendWebFile(req, "app.js", "text/javascript; charset=utf-8");
  });

  // API-3: login and logout
  router->http_post("/api/login", handleLogin);
  router->http_post("/api/logout", handleLogout);

  // API-4 and API-5 add their /api/... routes here later

  // API-2.3: every other address -> 404 in the shared error format (API-1.2)
  router->non_matched_request_handler([](auto req) {
    return req->create_response(restinio::status_not_found())
        .append_header(restinio::http_field::content_type, "application/json")
        .set_body(errorJson("Not found"))
        .done();
  });

  return router;
}

void runHttpServer(int port) {
  // Settings for RESTinio: timers, no logging, and our router
  using traits_t = restinio::traits_t<restinio::asio_timer_manager_t,
                                      restinio::null_logger_t, router_t>;

  try {
    std::cout << "HTTP server listening on port " << port << std::endl;

    // Runs until the program stops. Blocks this thread.
    restinio::run(restinio::on_this_thread<traits_t>()
                      .address("0.0.0.0") // All network interfaces, so other
                                          // computers can connect
                      .port(port)
                      .request_handler(createRouter()));
  } catch (const std::exception &e) {
    // E.g. the port is already in use. Must not crash the hub part of the
    // server.
    std::cerr << "HTTP server stopped: " << e.what() << std::endl;
  }
}
