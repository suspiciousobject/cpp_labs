cmake_minimum_required(VERSION 3.14)
project(newton_method_project)

set(CMAKE_CXX_STANDARD 17)

set(HEADERS
    newton.hpp
)

set(SOURCES
    newton.cpp
)

add_library(newton_lib ${SOURCES} ${HEADERS})

enable_testing()

find_package(Catch2 REQUIRED)

add_executable(tests_catch tests.cpp)
target_link_libraries(tests_catch newton_lib Catch2::Catch2WithMain)
add_test(NAME tests_catch COMMAND tests_catch)

find_package(GTest REQUIRED)

add_executable(tests_gtest gtest_newton.cpp)
target_link_libraries(tests_gtest newton_lib GTest::gtest_main)
add_test(NAME tests_gtest COMMAND tests_gtest)

install(TARGETS newton_lib
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
)
install(FILES newton.hpp
        DESTINATION include
)
