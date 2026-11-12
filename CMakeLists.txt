cmake_minimum_required(VERSION 3.16)
project(fancy_home CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Put all programs directly in build/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

add_subdirectory(lib)
add_subdirectory(devices/common)
add_subdirectory(devices/input)
add_subdirectory(tests)
