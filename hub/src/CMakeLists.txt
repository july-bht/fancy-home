set(INC ../inc)

# Here is where you put the source files
set(SRC
    main.cpp
    udp_listener.cpp
    device.cpp
    device_registry.cpp
    server_connection.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../interfaces/net/src/message.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../interfaces/enh/src/device_message.cpp
)

add_executable(hub ${SRC})

target_include_directories(hub PUBLIC ${INC})
target_sources(hub PUBLIC ${SRC})
