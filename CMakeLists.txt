cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(googletest)


add_executable(tests 
    tests/PositionTests.cpp
    tests/ArraySequenceTests.cpp
    tests/DynamicArrayTests.cpp
    tests/LinkedListTests.cpp
    tests/ListSequenceTests.cpp
    tests/HashTableTests.cpp
    tests/PlayerIdTests.cpp
    tests/PointTests.cpp
    tests/CellTests.cpp
    tests/BoardTests.cpp)


target_include_directories(tests PRIVATE
    includes
    includes/game
    includes/game/board
    includes/containers
    includes/exceptions
    includes/containers/dictionary
    includes/containers/sequences)

target_link_libraries(tests PRIVATE gtest_main)