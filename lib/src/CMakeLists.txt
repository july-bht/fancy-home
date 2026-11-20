set(INC ../inc)

# Here is where you put the source files
set(SRC 
    main.cpp
    log.cpp
)

add_executable(lib ${SRC})

target_include_directories(lib PUBLIC ${INC})
target_sources(lib PUBLIC ${SRC})
