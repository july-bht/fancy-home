set(INC ../inc)

# Here is where you put the source files
set(SRC
    main.cpp
    udp_listener.cpp      
    device.cpp            
    device_registry.cpp   
)

add_executable(hub ${SRC})

target_include_directories(hub PUBLIC ${INC})
target_sources(hub PUBLIC ${SRC})
