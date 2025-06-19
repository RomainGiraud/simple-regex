cmake_minimum_required(VERSION 3.10)

project(regex)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(fmt CONFIG REQUIRED)

add_executable(regex main.cpp StateMachine.cpp)

target_link_libraries(regex PRIVATE fmt::fmt)

enable_testing()
add_executable(tests tests.cpp StateMachine.cpp)

find_package(GTest CONFIG REQUIRED)
target_link_libraries(tests PRIVATE fmt::fmt)
target_link_libraries(tests PRIVATE GTest::gtest GTest::gtest_main GTest::gmock GTest::gmock_main)

# add_test(AllTestsInMain tests)

include(GoogleTest)
gtest_discover_tests(tests)
