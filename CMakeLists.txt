cmake_minimum_required(VERSION 4.4)
project(multi_thread_analyzer)

set(CMAKE_CXX_STANDARD 23)

find_package(PkgConfig REQUIRED)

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