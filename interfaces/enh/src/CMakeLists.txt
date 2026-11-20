set(INC ../inc)

# Here is where you put the source files
set(SRC 
    main.cpp
    device_message.cpp
)

add_executable(enh ${SRC})

target_include_directories(enh PUBLIC ${INC})
target_sources(enh PUBLIC ${SRC})
