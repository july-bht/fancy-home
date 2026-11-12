if(NOT TARGET gpio)
    return()
endif()

add_executable(button_device src/main.cpp src/button.cpp src/button_device.cpp)
target_include_directories(button_device PRIVATE
    ${PROJECT_SOURCE_DIR}/config
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)
target_link_libraries(button_device PRIVATE gpio device_common)
