#ifndef DATABASE_WORKER_H
#define DATABASE_WORKER_H

#include <string>
#include <thread>
#include <variant>

#include "database.h"
#include "message_queue.h"

// ==== Message data types ====
struct ReadingData {    // SRV-1.3: save one reading from a hub
  std::string deviceId; // The device ID of the reading
  int value = 0;        // The value of the reading(initialized to 0)
};

// A struct to represent a stop message for the database thread
struct StopData {};

// A variant type that can hold either a ReadingData or a StopData
using DatabaseData = std::variant<ReadingData, StopData>;

// what goes into the message queue
struct DatabaseMessage {
  DatabaseData data; // The data to be processed by the database thread
};

// ==== The databse thread ====
class DatabaseWorker {
private:
  // A staticsize value that doesn not change in any instances of the class.
  static const unsigned long QUEUE_SIZE = 100;

  void databaseThread(); // The function that runs in the database thread

  // Handlers
  void handle(const ReadingData &reading); // Handle a reading data message (ReadingData from database.h)
  void handle(const StopData &stop);       // Handle a stop data message (StopData from database.h)

  Database &db;                                    // The database object that handles the actual database operations
  MessageQueue<DatabaseMessage> queue{QUEUE_SIZE}; // The message queue that holds the messages to be processed by the database thread
  bool running = true;                             // A flag to indicate if the database thread is running
  std::thread worker;                              // The database thread

public:
  // CONSTRUCTOR & DESTRUCTOR
  explicit DatabaseWorker(Database &db); // Constructor that takes a reference to a Database object
  ~DatabaseWorker();                     // Destructor that stops the database thread and joins it

  void add(const std::string &deviceId, int value); // Push a message into the queue
};

#endif // DATABASE_WORKER_H