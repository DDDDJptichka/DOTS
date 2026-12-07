cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(googletest)
add_executable(tests tests/PositionTests.cpp)

target_include_directories(tests PRIVATE Includes)
target_link_libraries(tests PRIVATE gtest_main)