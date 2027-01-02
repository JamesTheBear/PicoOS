# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work. I had to move from CLion due to lack of Pico SDK.
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico2 CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(PicoOS C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add Lua
file(GLOB LUA_FILES ${CMAKE_CURRENT_LIST_DIR}/lua/src/*.c)
list(FILTER LUA_FILES EXCLUDE REGEX "/luac?\\.c$")
add_library(lua STATIC ${LUA_FILES})
target_include_directories(lua PUBLIC ${CMAKE_CURRENT_LIST_DIR}/lua/src)
target_compile_definitions(lua PUBLIC LUA_32BITS)

# Add PicoOS
add_executable(PicoOS main.cpp )
target_compile_definitions(PicoOS PRIVATE PICO_STACK_SIZE=0x1000)

pico_set_program_name(PicoOS "PicoOS")
pico_set_program_version(PicoOS "0.2")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(PicoOS 0)
pico_enable_stdio_usb(PicoOS 1)

# Add the library to the build
target_link_libraries(PicoOS
        pico_stdlib
        lua)

# Add the standard files to the build
target_include_directories(PicoOS PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

pico_add_extra_outputs(PicoOS)

