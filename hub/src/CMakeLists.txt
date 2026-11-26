set(INC ../inc)

# Here is where you put the source files
set(SRC 
    main.cpp
    device.cpp
    device_registry.cpp
    server_connection.cpp
    ../../interfaces/net/src/message.cpp
)

add_executable(hub ${SRC})

target_include_directories(hub PUBLIC ${INC})
target_sources(hub PUBLIC ${SRC})