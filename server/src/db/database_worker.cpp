#include "../../inc/db/database_worker.h"

#include <iostream>
#include <algorithm>

#include "../../inc/error_log.h" // SRV-5.1: logError()

// CONSTRUCTOR that takes a reference to a Database object
DatabaseWorker::DatabaseWorker(Database &db)
    : db(db) {
  // Start the database thread
  worker = std::thread(&DatabaseWorker::databaseThread, this);
}

// DESTRUCTOR that stops the database thread and joins it
DatabaseWorker::~DatabaseWorker() {

  // Push a stop message into the queue
  DatabaseMessage stopMessage{StopData{}};
  queue.push(stopMessage);

  // Wait for the database thread to finish
  if (worker.joinable()) {
    // Join the database thread
    worker.join();
  }
}

// Push a message into the queue
void DatabaseWorker::add(const std::string &deviceId, double value) {

  // Push a reading data message into the queue
  queue.push(DatabaseMessage{ReadingData{deviceId, value}});
}

// The function that runs in the database thread
void DatabaseWorker::databaseThread() {
  // While the database thread is running
  while (running) {
    DatabaseMessage message; // Create a message object to hold the popped message
    queue.pop(message);      // Pop a message from the queue (this will block if the queue is empty)

    // Handle the message based on its type
    std::visit([this](auto &&arg) { handle(arg); }, message.data);
  }
}

// Handle a reading data message (ReadingData from database.h)
void DatabaseWorker::handle(const ReadingData &reading) {

  std::string timestamp = db.getTimestampNow(); // Get the current timestamp from the database

  // Append the reading to the database and check if it was successful
  if (!db.appendReading(reading.deviceId, reading.value, timestamp)) {
    logError("database", "Kunne ikke gemme måling fra " + reading.deviceId + " (findes enheden i DEVICES?)");; // Log an error if the append fails
  }
}

// Handle a stop data message (StopData from database.h)
void DatabaseWorker::handle(const StopData &stop) {
  running = false; // Set the running flag to false to stop the database thread
}

// Push a new preference into the queue
void DatabaseWorker::addPreference(const std::string &input, const std::vector<std::string> &outputs) {
  queue.push(DatabaseMessage{PreferenceData{input, outputs}});
}

// Handle a preference message: replace the button's lights in the database (DB-4.1)
void DatabaseWorker::handle(const PreferenceData &preference) {
  std::string timestamp = db.getTimestampNow(); // Get the current timestamp from the database

  // 1. Delete the links the user has removed
  std::vector<Database::preference> oldLinks;
  db.fetchPreferencesByInput(preference.input, oldLinks);

  // 2. Delete the links that are no longer wanted
  for (const Database::preference &link : oldLinks) {

    // Check if the output_id is still in the new list of outputs
    bool stillWanted = std::find(preference.outputs.begin(), preference.outputs.end(), link.output_id) != preference.outputs.end();
    
    // If the output_id is not in the new list, delete the link from the database
    if (!stillWanted) {
      db.deletePreference(link.pref_id);
    }
  }

   // 2. Add the links the user wants. appendPreference() only updates the time if the link exists.
  for (const std::string &output : preference.outputs) {
    if (!db.appendPreference(preference.input, output, timestamp)) {
      logError("database", "Kunne ikke gemme præference " + preference.input + " -> " + output);
    }
  }
}