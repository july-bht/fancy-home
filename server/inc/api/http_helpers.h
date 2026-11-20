// Shared helpers for the HTTP API: short type names and small functions
// that send JSON and read the token. Used by every API file.

#ifndef HTTP_HELPERS_H
#define HTTP_HELPERS_H

#include <restinio/all.hpp>
#include <nlohmann/json.hpp>

#include <string>

// RESTinio types used a lot, so they are given shorter names
using json = nlohmann::json;
using router_t = restinio::router::express_router_t<>; // The router decides which function answers which address
using request_t = restinio::request_handle_t;
using status_t = restinio::request_handling_status_t;
using params_t = restinio::router::route_params_t;

// Sends a JSON body with the given status code
status_t sendJson(const request_t &req, restinio::http_status_line_t status, const json &body);

// Sends an error in the shared format {"error": "..."} (API-1.2)
status_t sendError(const request_t &req, restinio::http_status_line_t status, const std::string &message);

// Returns the token from "Authorization: Bearer <token>" ("" if there is none)
std::string tokenFromRequest(const request_t &req);

// Finds the home for the request's token.
// Returns -1 if the header is missing or the token is unknown (API-3.2).
int homeFromRequest(const request_t &req);

// Answers 405 when the address exists but the method is wrong 
// Shared 
status_t methodNotAllowed(const request_t &req, params_t);

#endif // HTTP_HELPERS_H
