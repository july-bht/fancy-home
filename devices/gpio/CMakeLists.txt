# GPIO wrapper: only built where libgpiod is installed (i.e. on the Pi).
# Lives under devices/ because only the device programs use it.
find_package(PkgConfig)
if(PKG_CONFIG_FOUND)
    pkg_check_modules(GPIOD IMPORTED_TARGET libgpiod)
endif()

if(GPIOD_FOUND)
    add_library(gpio src/gpio.cpp)
    target_include_directories(gpio PUBLIC inc)
    target_link_libraries(gpio PUBLIC PkgConfig::GPIOD)

    # libgpiod v1 and v2 have different APIs
    if(GPIOD_VERSION VERSION_GREATER_EQUAL 2)
        target_compile_definitions(gpio PUBLIC GPIOD_V2)
    endif()
else()
    message(STATUS "libgpiod not found - device programs will not be built")
endif()
