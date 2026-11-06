// The shared error format for the API (API-1.2): {"error": "<message>"}

#ifndef API_ERROR_H
#define API_ERROR_H

#include <string>

// Builds the JSON body for an error response.
// Quotes and backslashes in the message are escaped, so the result is always valid JSON.
inline std::string errorJson(const std::string &message) {
  std::string escaped;
  for (char c : message) {
    if (c == '"' || c == '\\') {
      escaped += '\\';  // Put a backslash in front of " and \ .
    }
    escaped += c;
  }
  return "{\"error\": \"" + escaped + "\"}";
}

#endif