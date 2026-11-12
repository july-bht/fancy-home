cmake_minimum_required(VERSION 3.20)
project(Database_Testing CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Locate the SQLite3 package
find_package(SQLite3 REQUIRED)

# Make library DatabaseLib
add_library(DatabaseLib STATIC
        src/database.cpp
        src/HomesAndHubs.cpp
        src/Preferences.cpp
        src/Readings.cpp
)


add_library(Project::Database ALIAS DatabaseLib) # alias

# Include headers
target_include_directories(DatabaseLib PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
)
# include sqlite
target_link_libraries(DatabaseLib PUBLIC
        SQLite::SQLite3
)

# 4. Testing executables
add_executable(GetFetchOtherFunctionsTest database_test.cpp)
target_link_libraries(GetFetchOtherFunctionsTest PRIVATE Project::Database)

add_executable(AddFunctionsTest database_addstuff_test.cpp)
target_link_libraries(AddFunctionsTest PRIVATE Project::Database)
