#include "../../inc/db/database_worker.h"

#include <iostream>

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
void DatabaseWorker::add(const std::string &deviceId, int value) {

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
    std::cerr << "Failed to append reading for device: " << reading.deviceId << std::endl; // Log an error if the append fails
  }
}

// Handle a stop data message (StopData from database.h)
void DatabaseWorker::handle(const StopData &stop) {
  running = false; // Set the running flag to false to stop the database thread
}