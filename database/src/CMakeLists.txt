set(INC ../inc)

# Here is where you put the source files
set(SRC 
    main.cpp
    database.cpp
    homes.cpp
    preferences.cpp
    readings.cpp
)

add_executable(database ${SRC})

target_include_directories(database PUBLIC ${INC})
target_sources(database PUBLIC ${SRC})
