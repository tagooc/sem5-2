cmake_minimum_required(VERSION 3.10)
project(MatrixBenchmark)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Release)
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")

add_executable(matrix_benchmark main.cpp matrix.cpp)
target_include_directories(matrix_benchmark PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Создаем кастомную цель для запуска и копирования
add_custom_target(run_benchmark
    COMMAND ./matrix_benchmark
    COMMAND ${CMAKE_COMMAND} -E make_directory ../results
    COMMAND ${CMAKE_COMMAND} -E copy *.csv ../results/
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    DEPENDS matrix_benchmark
    COMMENT "Running benchmark and copying results to ../results/"
)