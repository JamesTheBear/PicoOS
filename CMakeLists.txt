cmake_minimum_required(VERSION 3.20)
project(PicoOS C CXX)

set(CMAKE_CXX_STANDARD 17)

# Build Lua, leaving out its two standalone programs
file(GLOB LUA_FILES lua/src/*.c)
list(FILTER LUA_FILES EXCLUDE REGEX "/luac?\\.c$")
add_library(lua STATIC ${LUA_FILES})
target_include_directories(lua PUBLIC lua/src)

# Build PicoOS and connect Lua to it
add_executable(PicoOS main.cpp)
target_link_libraries(PicoOS lua)
