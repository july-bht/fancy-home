// The HTTP part of the server, built with RESTinio (KNP lesson 10).

#include "../../inc/api/http_api.h"

#include <restinio/all.hpp>

#include <iostream>
#include <string>

#include "../../config/web_server_config.h"
#include "../../inc/api_error.h"

// The router decides which function answers which address
using router_t = restinio::router::express_router_t<>;

// Sends one file from the web folder with the right Content-Type (API-2.2).
// Answers 404 if the file does not exist.
static restinio::request_handling_status_t sendWebFile(
    const restinio::request_handle_t &req,
    const std::string &fileName,
    const char *contentType) {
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

  // API-3, API-4 and API-5 add their /api/... routes here later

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
  using traits_t = restinio::traits_t<
      restinio::asio_timer_manager_t,
      restinio::null_logger_t,
      router_t>;

  try {
    std::cout << "HTTP server listening on port " << port << std::endl;

    // Runs until the program stops. Blocks this thread.
    restinio::run(
        restinio::on_this_thread<traits_t>()
            .address("0.0.0.0")  // All network interfaces, so other computers can connect
            .port(port)
            .request_handler(createRouter()));
  } catch (const std::exception &e) {
    // E.g. the port is already in use. Must not crash the hub part of the server.
    std::cerr << "HTTP server stopped: " << e.what() << std::endl;
  }
}