#include "../inc/error_log.h"

#include <ctime>    // std::time, localtime_r, std::strftime
#include <fstream>  // std::ofstream
#include <iostream> // std::cerr
#include <mutex>    // std::mutex, std::lock_guard
#include <string>   // std::string

#include "../../config/server_config.h" // config::ERROR_LOG_FILE

static std::mutex logMutex; // The hub threads, the HTTP thread and the database thread all write to the log

// The time now as ISO 8601 in Danish time ("2026-12-01T13:05:12" same format as the database)
static std::string timeNow() {
  std::time_t now = std::time(nullptr); // Get the current time as a time_t object
  std::tm local{}; // Create a tm struct to hold the local time

  localtime_r(&now, &local); // localtime_r: safe to use from several threads
  char buffer[20]; // Buffer to hold the formatted time string

  // Format the time as ISO 8601 and store it in the buffer
  std::strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%S", &local);
  return buffer; // Return the formatted time string
}

// Writes one line to the log file and to the terminal
// who: which hub or part of the server
// message: what went wrong
void logError(const std::string &who, const std::string &message) {
  const std::string line = timeNow() + " | " + who + " | " + message;

  std::lock_guard<std::mutex> lock(logMutex); // One line at a time, so lines are never mixed
  std::cerr << line << std::endl; // Also in the terminal, as before

  // Open, write, close: the line is on the disk right away, also if the server crashes afterwards
  std::ofstream file(config::ERROR_LOG_FILE, std::ios::app); // app: add to the end (never overwrite)

  // Write the line to the log file if it was opened successfully
  if (file) {
    file << line << '\n';
  }
}