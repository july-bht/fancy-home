# Skip this program if the GPIO code was not built
if(NOT TARGET gpio)
    return()
endif()

# The output device program
add_executable(output_device
    src/main.cpp
    src/light.cpp
    src/output_device.cpp
    src/light_device.cpp
)

# So we can include device_config.h and the output device headers
target_include_directories(output_device PRIVATE
    ${PROJECT_SOURCE_DIR}/config
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

# Use the shared GPIO and device code
target_link_libraries(output_device PRIVATE gpio device_common)