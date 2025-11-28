cmake_minimum_required(VERSION 3.20)
set(CMAKE_EXPORT_COMPILE_COMMANDS on)
set(CXX_STANDARD 17)
set(CXX_STANDARD_REQUIRED on)

project(test LANGUAGES CXX)

add_executable(test main.cpp ../time.cpp)
add_subdirectory(googletest)
target_link_options(test PRIVATE "-fsanitize=address")
target_link_libraries(test PRIVATE gtest gmock)
