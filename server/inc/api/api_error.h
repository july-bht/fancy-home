// The shared error format for the API (API-1.2): {"error": "<message>"}

#ifndef API_ERROR_H
#define API_ERROR_H

#include <nlohmann/json.hpp>
#include <string>

// Builds the JSON body for an error response.
// nlohmann::json escapes quotes etc., so the result is always valid JSON.
inline std::string errorJson(const std::string &message) {
  return nlohmann::json{{"error", message}}.dump();
}

#endif


