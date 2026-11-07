// No mutex needed: RESTinio runs on one thread (on_this_thread),
// so only one request uses the table at a time.

#include <random>
#include <string>
#include <unordered_map>

#include "../inc/token_storage.h"

// The hash map: lookup takes O(1) time on average (DOA)
static std::unordered_map<std::string, int> tokens;
// using unordered_map instead of map because we don't need to sort the tokens,
// and unordered_map has better average performance for lookups.

// Create a unique random token: 16 random bytes (128 bits) as 32 hex characters.
// Every bit comes from the operating system's random source, so tokens
// cannot be guessed.
std::string createToken(int homeId) {
  std::random_device rand; // Uses the operating system's random source
  const char *hex = "0123456789abcdef";

  std::string token;
  do {
    token.clear();
    for (int i = 0; i < 16; ++i) {
      const unsigned byte = rand() & 0xFF; // One random byte
      token += hex[byte >> 4];             // High 4 bits
      token += hex[byte & 0x0F];           // Low 4 bits
    }
  } while (tokens.count(token) != 0); // Practically never repeats, but be sure

  // Store the token and its associated home ID in the hash map
  tokens[token] = homeId;

  return token; // Return the generated token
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
