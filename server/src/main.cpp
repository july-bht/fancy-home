#include <csignal> // std::signal, SIGPIPE
#include <iostream>
#include <thread>   // std::thread for the HTTP server
#include <unistd.h> // close

#include "../inc/error_log.h"  // SRV-5.1: logError()

// configs
#include "../../config/server_config.h"
#include "../../config/web_server_config.h"

// Server files
#include "../inc/hub_reader.h" // SRV-1.3
#include "../inc/tcp_server.h"
#include "../inc/hub_connection.h" // ConnectedHubs
#include "../inc/hub_reader.h"

// API files
#include "../inc/api/http_api.h"
#include "../inc/api_data.h" // connectApiToDatabase()

// Database files
#include "../inc/db/database_worker.h" // SRV-4.3
#include "database.h"

// The function that handles a hub connection
static void runHub(int hubSocket, DatabaseWorker &database, Database &db, ConnectedHubs &connectedHubs) {
  handleHubData(hubSocket, database, db, connectedHubs); // Returns when the hub disconnects
  connectedHubs.removeHub(hubSocket);          
  close(hubSocket);
}

int main() {
  std::cout << "Starting" << std::endl;

  // Do not die when sending to a client that has disappeared
  std::signal(SIGPIPE, SIG_IGN);

  // DB-1.2: open the database and create the tables if they do not exist
  Database db;
  if (!db.init()) {
    std::cerr << "Failed to open database" << std::endl;
    return 1;
  }

  ConnectedHubs connectedHubs;

  // SRV-4.3: the only thread that writes to the database. Created before any hub can connect.
  DatabaseWorker database(db);

  connectApiToDatabase(db, database);
    connectApiToHubs(connectedHubs); // SRV-3.2: the API can send to the hubs

  // API-2: the web page and the API on port 8080, in its own thread.
  // runHttpServer() never returns, so it cannot run in main's thread together with the hub loop.
  std::thread httpThread(runHttpServer, config::HTTP_PORT);

  // TcpServer server = TcpServer(SERVER_PORT);
  TcpServer server(config::SERVER_PORT);

  // Start the server
  if (!server.start()) {
    std::cerr << "Failed to start server" << std::endl;
    return 1;
  }
  std::cout << "Server started successfully" << std::endl;

  // Accept connections from hubs in a loop
  while (true) {
    // Accept a connection from a hub
    int hubSocket = server.acceptHub();

    // Error handling for acceptHub
    if (hubSocket < 0) {
      logError("server", "Kunne ikke tage imod en hub");
      continue;
    }

    // Handle the hub connection 
    // handleHubData(hubSocket, database, db, connectedHubs);
    //close(hubSocket); // Close the hub socket after handling the data

    // Run the hub handling in a separate thread
      std::thread(runHub, hubSocket, std::ref(database), std::ref(db), std::ref(connectedHubs)).detach();
  }

  httpThread.join(); // Wait for the HTTP server thread to finish (it won't, but it's good practice)
  return 0;
}