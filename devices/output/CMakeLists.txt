# Skip this program if the GPIO code was not built
if(NOT TARGET gpio)
    return()
endif()

# The output device program
add_executable(output_device src/main.cpp src/light.cpp)

# So we can include device_config.h
target_include_directories(output_device PRIVATE ${PROJECT_SOURCE_DIR}/config)

# Use the shared GPIO code
target_link_libraries(output_device PRIVATE gpio device_common)

