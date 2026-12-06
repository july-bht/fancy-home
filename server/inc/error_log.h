#ifndef ERROR_LOG_H
#define ERROR_LOG_H

#include <string>

// who: which hub or part of the server
// message: what went wrong, in plain words
void logError(const std::string &who, const std::string &message);

#endif // ERROR_LOG_H