cmake_minimum_required(VERSION 3.15)
project(QuickXorHash VERSION 1.0 LANGUAGES CXX)

# Require C++11 for std::uint64_t and standard vectors
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find Git on the system
find_package(Git REQUIRED)

# This command dynamically updates ALL submodules in .gitmodules
message(STATUS "Updating all Git submodules...")
execute_process(
    COMMAND ${GIT_EXECUTABLE} submodule update --init --recursive
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMAND_ERROR_IS_FATAL ANY
)

# Loop through every item inside the "external" folder
file(GLOB subdirectories RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}/external ${CMAKE_CURRENT_SOURCE_DIR}/external/*)

foreach(dir ${subdirectories})
    # If it is a directory and contains a CMakeLists.txt, include it automatically
    if(IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/external/${dir} AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/external/${dir}/CMakeLists.txt)
        add_subdirectory(external/${dir})
    endif()
endforeach()

# 1. Create a library out of your implementation
add_library(QuickXorHash
    QuickXorHash.cpp
    QuickXorHash.h
)

target_link_libraries (QuickXorHash PRIVATE ll_base64)