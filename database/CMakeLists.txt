cmake_minimum_required(VERSION 3.20)
project(Database_Testing CXX)

set(CMAKE_CXX_STANDARD 14)

# 1. Locate the SQLite3 package
find_package(SQLite3 REQUIRED)

# 2. Define the executable
add_executable(Database_Testing database_test.cpp src/database.cpp
        inc/database.h
        database_test.cpp)

# link stuff
target_include_directories(Database_Testing PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/inc)
target_link_libraries(Database_Testing PRIVATE SQLite3::SQLite3) # need for sqlite
