#ifndef SHARED_CONFIG_H
#define SHARED_CONFIG_H

namespace config {
// Server
constexpr int SERVER_PORT = 4400;
constexpr const char *ERROR_LOG_FILE = "server_errors.log"; // (SRV-5.1)

// Hub
constexpr int HUB_PORT = 4500;

// Web
constexpr int HTTP_PORT = 8080;    // HTTP port for the web page and the API (API-2.1)
constexpr const char *WEB_FOLDER = "web/";  // Where index.html, style.css and app.js are
}
#endif