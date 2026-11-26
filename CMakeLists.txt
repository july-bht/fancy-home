# Top-level CMake file for the whole project
cmake_minimum_required(VERSION 3.15...4.11)
project(FancyHome LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Each part has its own CMakeLists.txt
add_subdirectory(database)
add_subdirectory(database)
add_subdirectory(server)
add_subdirectory(hub)
