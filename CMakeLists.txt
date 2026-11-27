cmake_minimum_required(VERSION 3.24)

project(logger
    VERSION 1.0.0
    DESCRIPTION "Header-only C++20 color logger with themes"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(logger INTERFACE)
add_library(logger::logger ALIAS logger)

target_include_directories(logger INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(logger INTERFACE cxx_std_20)

option(LOGGER_BUILD_EXAMPLES "Build logger examples" ON)

if (LOGGER_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
