// Data for the admin's own home: readings and devices (API-4).

#ifndef DATA_API_H
#define DATA_API_H

#include "http_helpers.h"

// Adds GET /api/readings and GET /api/devices to the router
void addDataRoutes(router_t &router);

#endif // DATA_API_H