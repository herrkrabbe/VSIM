cmake_minimum_required(VERSION 3.10)
project(Lua C)

file(GLOB LUA_SOURCES "src/*.c")
list(REMOVE_ITEM LUA_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/lua.c" "${CMAKE_CURRENT_SOURCE_DIR}/src/luac.c")

# Build Lua Static Library
add_library(liblua STATIC ${LUA_SOURCES})
target_include_directories(liblua PUBLIC src)