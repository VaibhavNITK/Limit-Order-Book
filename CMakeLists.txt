cmake_minimum_required(VERSION 3.16)
project(LimitOrderBook VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -O3)
endif()

# Header directory
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Core Library
add_library(lob_core
    src/OrderBook.cpp
)

# CLI Demo Executable
add_executable(lob_demo src/main.cpp)
target_link_libraries(lob_demo PRIVATE lob_core)

# Unit Test Executable
add_executable(test_order_book tests/test_order_book.cpp)
target_link_libraries(test_order_book PRIVATE lob_core)
