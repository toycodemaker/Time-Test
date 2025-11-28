cmake_minimum_required(VERSION 3.21)
project(learning LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS on)

add_executable(r main.cpp time.cpp)
target_compile_options(r PRIVATE "-fsanitize=address" "-g")
target_link_options(r PRIVATE "-fsanitize=address")

add_subdirectory(test)
