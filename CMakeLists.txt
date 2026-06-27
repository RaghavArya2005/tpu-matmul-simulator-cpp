cmake_minimum_required(VERSION 3.14)
project(tpu_matmul_simulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Warnings
if (CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include_directories(include)

# Core simulator library
add_library(tpu_sim
    src/pe.cpp
    src/systolic_array.cpp
    src/scheduler.cpp
    src/visualizer.cpp
)

# Link pthreads (needed for std::thread on Linux)
find_package(Threads REQUIRED)
target_link_libraries(tpu_sim Threads::Threads)

# 2x2 example executable
add_executable(matmul_2x2 examples/matmul_2x2.cpp)
target_link_libraries(matmul_2x2 tpu_sim)
