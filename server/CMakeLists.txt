# Builds the server program
add_executable(server
    src/main.cpp
    src/tcp_server.cpp
    src/hub_session.cpp
    src/http_api.cpp      # New in API-2
)

# std::thread needs the thread library
find_package(Threads REQUIRED)

# RESTinio: the HTTP library from KNP lesson 10 (API-2.1).
# It needs fmt, so fmt must be found first.
find_package(fmt REQUIRED)
find_package(restinio REQUIRED)

target_link_libraries(server PRIVATE Threads::Threads restinio::restinio)