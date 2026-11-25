# The light program needs GPIO, so it only builds where libgpiod is installed
if(TARGET gpio)
    add_executable(output_device
        src/light_main.cpp
        src/light.cpp
        src/output_device.cpp
        src/light_device.cpp
    )
    target_include_directories(output_device PRIVATE
        ${DEVICE_CONFIG_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
    )
    target_link_libraries(output_device PRIVATE gpio device_common)
endif()

# The display program uses I2C and the SSD1306_OLED_RPI library
# (system-installed on the Pi, same library as the space shooter project)
find_library(SSD1306_LIBRARY SSD1306_OLED_RPI)
if(SSD1306_LIBRARY)
    add_executable(display_device
        src/display_main.cpp
        ../lib/src/I2Cdriver.cpp 
        src/display.cpp
        src/output_device.cpp
        src/display_device.cpp
    )

    target_include_directories(display_device PRIVATE
        ${DEVICE_CONFIG_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
        ${CMAKE_CURRENT_SOURCE_DIR}/../lib/inc
    )
    target_link_libraries(display_device PRIVATE device_common ${SSD1306_LIBRARY})
else()
    message(STATUS "SSD1306_OLED_RPI not found - display device will not be built")
endif()
