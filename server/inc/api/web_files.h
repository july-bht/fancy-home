// The web page: sends index.html, style.css and app.js (API-2.2).

#ifndef WEB_FILES_H
#define WEB_FILES_H

#include "http_helpers.h"

// Adds the routes for the web page's files to the router
void addWebFileRoutes(router_t &router);

#endif // WEB_FILES_H
