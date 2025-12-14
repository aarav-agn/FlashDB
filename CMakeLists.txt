cmake_minimum_required(VERSION 3.10)
project(FlashDB)

set(CMAKE_CXX_STANDARD 17)
# Use # for comments in CMake, not //
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3") 

include_directories(include)

add_executable(flashdb src/main.cpp)
add_executable(sst_dump src/sst_dump.cpp)