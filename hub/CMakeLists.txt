# Builds the server program
add_executable(hub

    # The hub
    src/main.cpp
    
    # .cpp files
    src/device.cpp
    src/device_registry.cpp
    src/server_connection.cpp

    # extern files
    ../../interfaces/net/src/message.cpp
)

# std::thread needs the thread library
find_package(Threads REQUIRED)

