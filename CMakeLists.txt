set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
cmake_minimum_required(VERSION 4.1)
project(VTDiscord C)


set(BUILD_TESTING OFF)     
set(BUILD_CURL_EXE OFF)     
set(CURL_STATICLIB ON)      


set(CJSON_HIDE_SYMBOLS ON CACHE BOOL "" FORCE)
set(CJSON_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)


add_executable(VTDiscord src/main.c)

target_link_libraries(VTDiscord PRIVATE yyjson curl)


