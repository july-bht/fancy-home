// Shared helpers for the HTTP API (see http_helpers.h).

#include "../../inc/api/http_helpers.h"
#include "../../inc/api/api_error.h"
#include "../../inc/api/token_storage.h"

// ========== STATUS CODES ===============

// Sends a JSON body with the given status code
status_t sendJson(const request_t &req, restinio::http_status_line_t status, const json &body) {
  return req->create_response(status)
      .append_header(restinio::http_field::content_type, "application/json")
      .set_body(body.dump()) // message body
      .done();               // send the response
}

// ============ ERRORS ================

// ERROR FORMAT:
// Sends an error in the shared format {"error": "..."} (API-1.2)
status_t sendError(const request_t &req, restinio::http_status_line_t status, const std::string &message) {
  return req->create_response(status)
      .append_header(restinio::http_field::content_type, "application/json")
      .set_body(errorJson(message))
      .done();
}

// Answers 405 when the address exists but the method is wrong
status_t methodNotAllowed(const request_t &req, params_t) {
  return sendError(req, restinio::status_method_not_allowed(), "Metoden er ikke tilladt");
}

// ========== TOKENS ================

// Returns the token from "Authorization: Bearer <token>" ("" if there is none)
std::string tokenFromRequest(const request_t &req) {
  const std::string header = req->header().get_field_or("Authorization", ""); // Get the Authorization header, or "" if it is missing
  const std::string prefix =
      "Bearer ";                                                           // The prefix for the Authorization header
  return header.rfind(prefix, 0) == 0 ? header.substr(prefix.size()) : ""; // If the header starts with "Bearer ", return the rest of
                                                                           // the string. Otherwise, return "".
}

// Finds the home for the request's token.
// Returns -1 if the header is missing or the token is unknown (API-3.2).
int homeFromRequest(const request_t &req) {
  const std::string token = tokenFromRequest(req);
  return token.empty() ? -1 : findHome(token);
}
