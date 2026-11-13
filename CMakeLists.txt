cmake_minimum_required(VERSION 3.16)

project(goodix_fingerprint_linux
    VERSION 0.1.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Enable useful compiler warnings.
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
)

# Locate libusb using pkg-config.
find_package(PkgConfig REQUIRED)

pkg_check_modules(LIBUSB REQUIRED
    IMPORTED_TARGET libusb-1.0
)

# Hardware discovery utility.
add_executable(goodix_probe
    tools/goodix_probe.c
)

target_link_libraries(goodix_probe PRIVATE
    PkgConfig::LIBUSB
)

# USB descriptor inspection utility.
add_executable(goodix_descriptors
    tools/goodix_descriptors.c
)

target_link_libraries(goodix_descriptors PRIVATE
    PkgConfig::LIBUSB
)

# Reusable USB communication library.
add_library(goodix_usb STATIC
    src/usb.c
)

target_include_directories(goodix_usb PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(goodix_usb PUBLIC
    PkgConfig::LIBUSB
)

# USB connection test utility.
add_executable(goodix_connection
    tools/goodix_connection.c
)

target_link_libraries(goodix_connection PRIVATE
    goodix_usb
)

# Reserve support for future automated tests.
enable_testing()