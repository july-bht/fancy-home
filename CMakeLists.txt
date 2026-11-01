cmake_minimum_required(VERSION 3.16)
project(fancy_home CXX)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Put all finished programs directly in build/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Shared code (GPIO)
add_subdirectory(lib)

# Input device (button)
add_subdirectory(devices/input)

# Output device (light)
add_subdirectory(devices/output)
