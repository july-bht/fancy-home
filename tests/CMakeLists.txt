# CMake file for the test tools. Build it on its own:

cmake_minimum_required(VERSION 3.16)
project(FancyHomeTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Put all programs directly in build/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

add_executable(test_udpmessage_io test_udpmessage_io.cpp)

# Reviewer tool: sends commands to a running output_device (IO-1.3).
# device_config.h lives in the repo's config/ folder, outside this tree.
add_executable(test_light_commands test_light_commands.cpp)
target_include_directories(test_light_commands PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../config)
