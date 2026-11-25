if(TARGET gpio)
    add_executable(button_device src/button_main.cpp src/button.cpp src/button_device.cpp)
    target_include_directories(button_device PRIVATE
        ${DEVICE_CONFIG_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
    )
    target_link_libraries(button_device PRIVATE gpio device_common)
endif()

add_executable(temperature_device
    src/temperature_main.cpp
    ../lib/src/BMI160.cpp
    src/temperature_device.cpp
)
target_include_directories(temperature_device PRIVATE
    ${DEVICE_CONFIG_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../lib/inc
)
target_link_libraries(temperature_device PRIVATE device_common)
