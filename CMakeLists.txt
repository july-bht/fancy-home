# Top-level CMake file for the whole project
cmake_minimum_required(VERSION 3.16)
project(FancyHome LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Put all programs directly in build/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Each part has its own CMakeLists.txt
add_subdirectory(lib)
add_subdirectory(devices/common)
add_subdirectory(devices/input)
add_subdirectory(devices/output)
add_subdirectory(tests)

# The server needs fmt and restinio. Skip it on machines without them:
# cmake -B build -DFANCY_BUILD_SERVER=OFF
option(FANCY_BUILD_SERVER "Build the server program" ON)
if(FANCY_BUILD_SERVER)
    add_subdirectory(server)
endif()
