// Preferences for the web page: which lights each button controls (API-5).

#ifndef PREFERENCES_API_H
#define PREFERENCES_API_H

#include "http_helpers.h"

// Adds GET /api/preferences and PUT /api/preferences/:input to the router
void addPreferenceRoutes(router_t &router);

#endif // PREFERENCES_API_H