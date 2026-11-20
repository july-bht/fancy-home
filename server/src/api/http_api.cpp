// The HTTP part of the server, built with RESTinio (KNP lesson 10).
// The handlers live in src/api/. This file only builds the router and starts the server.

#include <iostream> // For std::cout and std::cerr
#include <memory>   // For std::unique_ptr

#include "../../inc/api/api_error.h"    // For errorJson() that creates the shared error format {"error": "..."}
#include "../../inc/api/http_api.h"     // The public function runHttpServer() is declared in http_api.h
#include "../../inc/api/http_helpers.h" // For sendJson(), sendError(), tokenFromRequest() and homeFromRequest()

// The API files that handle the requests for each address
#include "../../inc/api/data_api.h"        // API-4: Data from own home
#include "../../inc/api/login_api.h"       // API-3: login and logout
#include "../../inc/api/preferences_api.h" // API-5: preferences
#include "../../inc/api/web_files.h"       // API-2.2: the web page and its files

// Builds the router: which function answers which request
static std::unique_ptr<router_t> createRouter() {
  // The router is a table of addresses and the functions that answer them. It is used by RESTinio to handle requests.
  auto router = std::make_unique<router_t>();

  // API-2.2: the web page and its files
  addWebFileRoutes(*router);    // API-2.2: the web page and its files
  addLoginRoutes(*router);      // API-3: login and logout
  addPreferenceRoutes(*router); // API-5: preferences
  addDataRoutes(*router);       // API-4: Data from own home

  // API-2.3: every other address -> 404 in the shared error format (API-1.2)
  router->non_matched_request_handler([](auto req) {
    return req->create_response(restinio::status_not_found())
        .append_header(restinio::http_field::content_type, "application/json")
        .set_body(errorJson("Ikke fundet"))
        .done();
  });
  return router;
}

void runHttpServer(int port) {
  // Settings for RESTinio: timers, no logging, and our router
  using traits_t = restinio::traits_t<restinio::asio_timer_manager_t, restinio::null_logger_t, router_t>;

  try {
    std::cout << "HTTP server listening on port " << port << std::endl;

    // Runs until the program stops. Blocks this thread.
    restinio::run(restinio::on_this_thread<traits_t>()
                      .address("0.0.0.0") // All network interfaces, so other computers can connect
                      .port(port)
                      .request_handler(createRouter()));
  } catch (const std::exception &e) {
    // E.g. the port is already in use. Must not crash the hub part of the server.
    std::cerr << "HTTP server stopped: " << e.what() << std::endl;
  }
}
