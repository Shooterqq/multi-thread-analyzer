cmake_minimum_required(VERSION 3.25)
project(multi_thread_analyzer)

set(CMAKE_CXX_STANDARD 23)

find_package(PkgConfig REQUIRED)
find_package(GTest REQUIRED)

pkg_check_modules(PCAP REQUIRED IMPORTED_TARGET libpcap)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_executable(multi_thread_analyzer src/main.cpp
        src/ThreadPool.cpp
        src/ThreadPool.h)

target_link_libraries(multi_thread_analyzer
        PRIVATE
        PkgConfig::PCAP
        PkgConfig::PQXX
)

add_executable(unit_tests
        tests/main.cpp
)

target_link_libraries(unit_tests
        PRIVATE
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(unit_tests)