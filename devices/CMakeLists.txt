# CMake file for the devices. Build it on its own:
#   cmake -S devices -B build
# The root CMakeLists.txt does not build devices.

cmake_minimum_required(VERSION 3.16)
project(FancyHomeDevices LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Put all programs directly in build/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# device_config.h lives in the repo's config/ folder, outside this tree
set(DEVICE_CONFIG_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../config")

# Shared GPIO wrapper (the gpio target; skipped when libgpiod is missing)
add_subdirectory(gpio)

# Device base classes and device ID generation
add_subdirectory(common)

# Device programs (they skip themselves if the gpio target is missing)
add_subdirectory(input)
add_subdirectory(output)
