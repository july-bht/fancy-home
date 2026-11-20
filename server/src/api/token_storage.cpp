// No mutex needed: RESTinio runs on one thread (on_this_thread),
// so only one request uses the table at a time.

#include <random>
#include <string>
#include <unordered_map>

#include "../../inc/api/token_storage.h"

// The hash map: lookup takes O(1) time on average (DOA)
static std::unordered_map<std::string, int> tokens;

// Create a unique random token of 32 hex characters (128 random bits).
// The randomness comes from the operating system, so tokens cannot be guessed.
std::string createToken(int homeId) {
  std::random_device rand; // The operating system's random source
  const char *hex = "0123456789abcdef";

  std::string token;
  do {
    token.clear();
    for (int i = 0; i < 32; ++i) {
      token += hex[rand() % 16]; // One random hex character (4 bits)
    }
  } while (tokens.count(token) != 0); // Try again if the token is taken (almost never)

  tokens[token] = homeId; // Remember which home this token belongs to
  return token;
}

// Find the home ID associated with a token
int findHome(const std::string &token) {
    // Look up the token in the hash map
    auto it = tokens.find(token); // O(1) average time complexity for lookup

    if (it == tokens.end()) {
        // BASE CASE: Token not found in the hash map
        return -1; // (-1 = not logged in)
    }
    return it->second; // Return the associated home ID if found
}

// Remove a token from the hash map when a user logs out (API-3.3)
void removeToken(const std::string &token) {
    tokens.erase(token); // O(1) average; does nothing if the token is unknown
}
