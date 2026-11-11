if(NOT TARGET gpio)
    return()
endif()

add_executable(input_device src/main.cpp src/button.cpp src/button_device.cpp)
target_include_directories(input_device PRIVATE ${PROJECT_SOURCE_DIR}/config)
target_link_libraries(input_device PRIVATE gpio device_common)
