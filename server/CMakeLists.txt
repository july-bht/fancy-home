# Builds the server program
add_executable(server

    # The server
    src/main.cpp
    src/tcp_server.cpp
    src/message_check.cpp # SRV-1.2: checks one message from a hub
    src/hub_reader.cpp    # SRV-1.3: reads messages from a hub
    src/hub_connection.cpp
    src/error_log.cpp      # SRV-5.1: the error log file

    # The API handlers, in src/api/
    src/api/http_api.cpp      # API-2 to API-5: the router
    src/api/http_helpers.cpp  # Shared helpers: sendJson, sendError, token
    src/api/web_files.cpp     # API-2.2: the web page's files
    src/api/login_api.cpp     # API-3: login and logout
    src/api/token_storage.cpp # API-3.2: token -> home
    src/api/preferences_api.cpp # API-5: preferences
    src/api/data_api.cpp      # API-4: readings and devices
    
    # The database worker, in src/db/
    src/db/database_worker.cpp   # SRV-4.3: the only thread that writes to the database

    # TEMPORARY: test data, later exchange for the database
    src/api_data.cpp        # Temporary test data, later the database

    # The message system, in src/message/
    ../interfaces/net/src/message.cpp
)

# std::thread needs the thread library
find_package(Threads REQUIRED)

# RESTinio: the HTTP library from KNP lesson 10. It needs fmt, so we find fmt first.
find_package(fmt REQUIRED)
find_package(restinio REQUIRED)

# nlohmann/json: reads and writes JSON
find_package(nlohmann_json REQUIRED) # we need this because RESTinio uses it for JSON responses

# Link the libraries to the server program
target_link_libraries(server PRIVATE
    Project::Database # Link to the database library
    Threads::Threads
    restinio::restinio
    nlohmann_json::nlohmann_json)