// The HTTP part of the server: 
// sends the web page and answers API calls (API-2).

#ifndef HTTP_API_H
#define HTTP_API_H

#include "../inc/api_error.h"

// Starts the HTTP server on the given port and keeps running.
// Blocks the thread it runs in, so start it in its own std::thread.
void runHttpServer(int port);

#endif