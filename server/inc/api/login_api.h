// Login and logout for the web page (API-3).

#ifndef LOGIN_API_H
#define LOGIN_API_H

#include "http_helpers.h"

// Adds POST /api/login and POST /api/logout to the router
void addLoginRoutes(router_t &router);

#endif // LOGIN_API_H
