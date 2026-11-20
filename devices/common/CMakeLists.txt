# Common device code: the Device base class and device ID generation
add_library(device_common
    src/device.cpp
    src/device_setup.cpp
)

target_include_directories(device_common PUBLIC
    inc
)
