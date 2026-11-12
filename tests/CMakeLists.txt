add_executable(test_udpmessage_io test_udpmessage_io.cpp)

# Reviewer tool: sends commands to a running output_device (IO-1.3)
add_executable(test_light_commands test_light_commands.cpp)
target_include_directories(test_light_commands PRIVATE ${PROJECT_SOURCE_DIR}/config)