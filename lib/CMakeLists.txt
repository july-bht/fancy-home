# GPIO-wrapper (bygges kun hvor libgpiod er installeret, dvs. på Pi'en)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GPIOD IMPORTED_TARGET libgpiod)

if(GPIOD_FOUND)
    add_library(gpio src/gpio.cpp)
    target_include_directories(gpio PUBLIC inc)
    target_link_libraries(gpio PUBLIC PkgConfig::GPIOD)

    # libgpiod v1 og v2 har forskellige API'er
    if(GPIOD_VERSION VERSION_GREATER_EQUAL 2)
        target_compile_definitions(gpio PUBLIC GPIOD_V2)
    endif()
else()
    message(STATUS "libgpiod not found - devices will not be built")
endif()
