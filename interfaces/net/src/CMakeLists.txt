set(INC ../inc)

# Here is where you put the source files
set(SRC 
    main.cpp
    message.cpp
)

add_executable(net ${SRC})

target_include_directories(net PUBLIC ${INC})
target_sources(net PUBLIC ${SRC})
