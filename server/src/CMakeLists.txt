set(INC ../inc)

# Here is where you put the source files
set(SRC 
    main.cpp
)

add_executable(server ${SRC})

target_include_directories(server PUBLIC ${INC})
target_sources(server PUBLIC ${SRC})
