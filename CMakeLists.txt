cmake_minimum_required(VERSION 3.15)
project(PdeCrankNicolsonPricer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
        -Wall 
        -Wextra 
        -Wpedantic 
        -Wconversion 
        -Wsign-conversion 
        -Werror=reorder
    )
endif()

# Core Quantitative Library
add_library(QuantLib STATIC
    src/BlackScholesExact.cpp
    src/TridiagonalSolver.cpp
    src/CrankNicolsonSolver.cpp
)
target_include_directories(QuantLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Executable App
add_executable(PricerApp src/main.cpp)
target_link_libraries(PricerApp PRIVATE QuantLib)

# Test Suite
add_executable(RunTests tests/test_convergence.cpp)
target_link_libraries(RunTests PRIVATE QuantLib)