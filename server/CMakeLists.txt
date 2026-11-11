# CMakeLists.txt for the server

# Minimum required version of CMake
cmake_minimum_required(VERSION 3.15...4.11)

# Builds the server program
add_executable(server
    src/main.cpp
    src/tcp_server.cpp
    src/api/http_api.cpp      # API-2: the router
    src/api/http_helpers.cpp  # sendJson(), sendError() ...
    src/api/web_files.cpp     # API-2.2: addWebFileRoutes()
)

# std::thread needs the thread library
find_package(Threads REQUIRED)

# RESTinio: the HTTP library from KNP lesson 10 (API-2.1).
# It needs fmt, so fmt must be found first.
find_package(fmt REQUIRED)
find_package(restinio REQUIRED)

target_link_libraries(server PRIVATE Threads::Threads restinio::restinio)