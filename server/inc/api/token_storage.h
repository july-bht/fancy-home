// Token storage for the API (API-3.2).
// Who is logged in: token -> home ID (API-3.2).
// Tokens only live in memory, so everyone is logged out when the server restarts.

#ifndef TOKEN_STORAGE_H
#define TOKEN_STORAGE_H

#include <string>

// Login OK: makes a random token and remembers which home it belongs to
std::string createToken(int homeId);

// Every request: finds the home for a token. -1 means "not logged in" (401)
int findHome(const std::string &token);

// Logout: forgets the token, so it no longer works (API-3.3)
void removeToken(const std::string &token);

#endif // TOKEN_STORAGE_H