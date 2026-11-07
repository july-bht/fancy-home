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

// Create a unique random token
std::string createToken(int homeId) {
  // Generate a non-deterministic random number
  std::random_device rand; // Uses the operating system's random source

  // Generate a unique token by combining the non-deterministic random number with a pseudo-random number
  std::string token = std::to_string(rand()) + std::to_string(random());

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

// TODO: implement removeToken function to delete a token from the hash map when a user logs out or the token expires.
