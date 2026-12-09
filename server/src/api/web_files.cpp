// The web page (API-2.2).
// When a browser opens the server's address, it asks for three files:
// index.html, style.css and javascript files. This file sends them from the web folder.

#include "../../inc/api/web_files.h" // addWebFileRoutes(), and request_t, status_t, router_t

#include <string> // std::string

#include "../../config.h" 
#include "../../inc/api/api_error.h"           // errorJson(), the shared error format

// req: the request we are answering
// fileName: the file in the web folder, e.g. "index.html"
// contentType: tells the browser what kind of file it is
// router: the router that handles the HTTP requests


// Sends one file from the web folder to the browser.
static status_t sendWebFile(const request_t &req, const std::string &fileName, const char *contentType) {
  try {
    auto file = restinio::sendfile(std::string(config::WEB_FOLDER) + fileName); // e.g. "web/index.html"
    // Answers 200 with the file
    return req->create_response() // 200 OK (the default)
        .append_header(restinio::http_field::content_type, contentType) // Content-Type: what kind of file it is
        .set_body(std::move(file)) // The body is the file. std::move: hand the file over instead of copying it
        .done(); // Send the answer
  } catch (const std::exception &) {
    // The file could not be opened (it does not exist, or the path is wrong):

    return req->create_response(restinio::status_not_found()) // 404 Not Found
        .append_header(restinio::http_field::content_type, "application/json")
         // answer 404 in the shared error format (API-1.2)
        .set_body(errorJson("Filen findes ikke: " + fileName)) // {"error": "Filen findes ikke: ..."}
        .done();
  }
}

// Tells the router which function answers each address of the web page (Called once from createRouter() in http_api.cpp.)
void addWebFileRoutes(router_t &router) {
  // Each route is a small lambda function that calls sendWebFile() with the right file name and content type.

  // GET /  
  router.http_get("/", [](auto req, auto) {
    return sendWebFile(req, "index.html", "text/html; charset=utf-8"); // charset=utf-8: so æ, ø, å show correctly
  });

  // GET /style.css 
  router.http_get("/style.css", [](auto req, auto) {
    return sendWebFile(req, "style.css", "text/css; charset=utf-8");
  });

  // GET /js/pages.js (and the other JavaScript files)
  router.http_get("/js/pages.js", [](auto req, auto) {
    return sendWebFile(req, "js/pages.js", "text/javascript; charset=utf-8");
  });
  router.http_get("/js/api.js", [](auto req, auto) {
    return sendWebFile(req, "js/api.js", "text/javascript; charset=utf-8");
  });
  router.http_get("/js/overview.js", [](auto req, auto) {
    return sendWebFile(req, "js/overview.js", "text/javascript; charset=utf-8");
  });
  router.http_get("/js/modals.js", [](auto req, auto) {
    return sendWebFile(req, "js/modals.js", "text/javascript; charset=utf-8");
  });
  router.http_get("/js/preferences.js", [](auto req, auto) {
    return sendWebFile(req, "js/preferences.js", "text/javascript; charset=utf-8");
  });
  router.http_get("/js/main.js", [](auto req, auto) {
    return sendWebFile(req, "js/main.js", "text/javascript; charset=utf-8");
  });

    // GET /icons/... (the icons on the overview). The names match the files in web/icons/
  router.http_get("/icons/button.svg", [](auto req, auto) {
    return sendWebFile(req, "icons/button.svg", "image/svg+xml");
  });
  router.http_get("/icons/sensor.svg", [](auto req, auto) {
    return sendWebFile(req, "icons/sensor.svg", "image/svg+xml");
  });
  router.http_get("/icons/light.svg", [](auto req, auto) {
    return sendWebFile(req, "icons/light.svg", "image/svg+xml");
  });
  router.http_get("/icons/screen.svg", [](auto req, auto) {
    return sendWebFile(req, "icons/screen.svg", "image/svg+xml");
  });
  router.http_get("/icons/settings.svg", [](auto req, auto) {
    return sendWebFile(req, "icons/settings.svg", "image/svg+xml");
  });
}