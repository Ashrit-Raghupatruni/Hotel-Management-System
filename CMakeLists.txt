cmake_minimum_required(VERSION 3.10)
project(HotelManagementAPI)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(PkgConfig REQUIRED)
pkg_check_modules(OPENSSL REQUIRED openssl)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# Add executable
add_executable(server server.cpp)

# Link libraries
target_link_libraries(server pthread)
target_link_libraries(server ${OPENSSL_LIBRARIES})
target_include_directories(server PRIVATE ${OPENSSL_INCLUDE_DIRS})
target_compile_options(server PRIVATE ${OPENSSL_CFLAGS_OTHER})

# Compiler flags
target_compile_options(server PRIVATE -Wall -Wextra)

# Alternative simple compilation command (if CMake is not preferred):
# g++ -std=c++17 -pthread -lssl -lcrypto server.cpp -o server
