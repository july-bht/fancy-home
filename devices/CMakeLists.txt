# All device-related code and programs are built from here.
# The root CMakeLists.txt only adds this directory.

# Shared GPIO wrapper (the gpio target; skipped when libgpiod is missing)
add_subdirectory(gpio)

# Device base classes and device ID generation
add_subdirectory(common)

# Device programs (they skip themselves if the gpio target is missing)
add_subdirectory(input)
add_subdirectory(output)
