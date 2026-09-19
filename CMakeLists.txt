cmake_minimum_required(VERSION 3.10)
project(RouteFinderCpp VERSION 1.0.0 LANGUAGES CXX)

# Set C++17 Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/Graph.cpp
)

# Define executable target
add_executable(routefinder ${SOURCES})

# Target include directories
target_include_directories(routefinder PRIVATE include)

# Optional compiler warnings for quality
if(MSVC)
    target_compile_options(routefinder PRIVATE /W4)
else()
    target_compile_options(routefinder PRIVATE -Wall -Wextra -pedantic)
endif()
