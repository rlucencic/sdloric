# sdloric: the Oric Atmos with SDL 3.
#
#   cmake -S . -B build -G Ninja && cmake --build build
#   build/sdloric --help
#
# The Oric itself is esp32oric's (../esp32oric/components/oric, platform
# independent), the runtime sdlemu's (../sdlemu), the 6502 esp32emu's
# (../esp32emu): all four cloned side by side.
cmake_minimum_required(VERSION 3.20)
project(sdloric C)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "" FORCE)
endif()

set(ESP32ORIC_DIR "${CMAKE_CURRENT_LIST_DIR}/../esp32oric" CACHE PATH "esp32oric checkout: the Oric")
if(NOT EXISTS "${ESP32ORIC_DIR}/components/oric/include/oric.h")
    message(FATAL_ERROR "No esp32oric at ${ESP32ORIC_DIR}: clone github.com/rlucencic/esp32oric beside sdloric")
endif()

add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../sdlemu" sdlemu)

file(GLOB ORIC_SOURCES CONFIGURE_DEPENDS "${ESP32ORIC_DIR}/components/oric/*.c")
add_executable(sdloric
    src/main.c
    src/keymap.c
    src/settings.c
    src/rom_store.c
    ${ORIC_SOURCES})
target_include_directories(sdloric PRIVATE
    src
    "${ESP32ORIC_DIR}/components/oric/include"
    "${ESP32ORIC_DIR}/components/oric")
# The 6502 as esp32oric's sdkconfig has it (no slow pages: the Oric's 6502
# runs flat at 1 MHz); not the host build's test hooks (M6502_HOST_HOOK,
# ORIC_HOST_HOOK)
sdlemu_add_cores(sdloric m6502)
target_link_libraries(sdloric PRIVATE sdlemu)
target_compile_options(sdloric PRIVATE -Wall -Wextra -Wno-unused-parameter -Wno-unused-result)

install(TARGETS sdloric)
