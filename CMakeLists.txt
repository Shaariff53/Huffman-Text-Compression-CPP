cmake_minimum_required(VERSION 3.10)
project(HuffmanSMSCompressor VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Add include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/HUFFMAN_TREE.cpp
    src/FileHandling.cpp
    src/SMS_COMPRESSOR.cpp
)

set(SERVER_SOURCES
    src/server.cpp
    src/HUFFMAN_TREE.cpp
    src/FileHandling.cpp
)

set(CLI_SOURCES
    src/DRIVER_FUNCTION.cpp
    src/HUFFMAN_TREE.cpp
    src/FileHandling.cpp
    src/SMS_COMPRESSOR.cpp
)

# CLI Application
add_executable(huffman ${CLI_SOURCES})
target_include_directories(huffman PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Web Server Application
add_executable(server ${SERVER_SOURCES})
target_include_directories(server PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Platform-specific linking
if(WIN32)
    target_link_libraries(server PRIVATE ws2_32)
else()
    target_link_libraries(server PRIVATE pthread)
endif()

# Compiler-specific options
if(MSVC)
    target_compile_options(huffman PRIVATE /W4 /O2)
    target_compile_options(server PRIVATE /W4 /O2)
else()
    target_compile_options(huffman PRIVATE -O2)
    target_compile_options(server PRIVATE -O2)
endif()

# Installation targets
install(TARGETS huffman server DESTINATION bin)
install(FILES README.md LICENSE CONTRIBUTING.md DESTINATION .)
install(DIRECTORY docs DESTINATION .)
install(FILES web/Index.html DESTINATION web)

# Print summary
message(STATUS "===========================================")
message(STATUS "Huffman SMS Compressor Build Configuration")
message(STATUS "===========================================")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "===========================================")
message(STATUS "Targets to build:")
message(STATUS "  - huffman (CLI application)")
message(STATUS "  - server (Web server application)")
message(STATUS "===========================================")
