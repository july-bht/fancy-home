// Shared helpers for the HTTP API (see http_helpers.h).

#include "../../inc/api/http_helpers.h"

#include "../../inc/api/api_error.h"

// Sends a JSON body with the given status code
status_t sendJson(const request_t &req, restinio::http_status_line_t status, const json &body) {
  return req->create_response(status)
      .append_header(restinio::http_field::content_type, "application/json") 
      .set_body(body.dump()) // message body
      .done(); // send the response
}

// Sends an error in the shared format {"error": "..."} (API-1.2)
status_t sendError(const request_t &req, restinio::http_status_line_t status, const std::string &message) {
  return req->create_response(status)
      .append_header(restinio::http_field::content_type, "application/json")
      .set_body(errorJson(message))
      .done();
}