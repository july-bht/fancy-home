# Builds the server program
add_executable(server
    src/main.cpp
    src/tcp_server.cpp

    src/http_api.cpp      # API-2 to API-5: the router and all handlers
    src/token_storage.cpp   # API-3.2: token -> home
    src/api_data.cpp      # Temporary test data, later the database
)

# std::thread needs the thread library
find_package(Threads REQUIRED)

# RESTinio: the HTTP library from KNP lesson 10. It needs fmt, so find fmt first.
find_package(fmt REQUIRED)
find_package(restinio REQUIRED)

# nlohmann/json: reads and writes JSON
find_package(nlohmann_json REQUIRED)

target_link_libraries(server PRIVATE
    Threads::Threads
    restinio::restinio
    nlohmann_json::nlohmann_json)