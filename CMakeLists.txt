cmake_minimum_required(VERSION 3.10)
project(SRFLP)

set(CMAKE_CXX_STANDARD 23)

add_executable(SRFLP SrflpSolver.cpp SrflpSolver.h
        main.cpp)

find_package(Threads REQUIRED)
target_link_libraries(SRFLP PRIVATE Threads::Threads)