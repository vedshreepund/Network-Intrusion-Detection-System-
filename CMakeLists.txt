cmake_minimum_required(VERSION 3.10)
project(NIDS)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

find_package(Threads REQUIRED)
find_library(PCAP_LIBRARY pcap REQUIRED)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(nids ${SOURCES})

target_link_libraries(nids ${PCAP_LIBRARY} Threads::Threads)
