#ifndef HUB_READER_H
#define HUB_READER_H

#include <cstddef> // for size_t

#include "./db/database_worker.h"
#include "hub_connection.h"

// Function to receive data from a hub socket into a buffer
// Returns false if the hub disconnected or an error happened.
bool receiveHubData(int hubSocket, void *buffer, size_t bufferSize);

// Function to handle data received from a hub socket and pass it to the database worker
void handleHubData(int hubSocket, DatabaseWorker &database, Database &db, ConnectedHubs &connectedHubs);

#endif // HUB_READER_H