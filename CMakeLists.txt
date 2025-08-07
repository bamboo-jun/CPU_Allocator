cmake_minimum_required(VERSION 3.10)
project(CPUallocater)

set(CMAKE_CXX_STANDARD 17)



add_executable(cpuallocater 
    main.cpp 
    allocater.cpp 
    task.h 
    allocater.h
)

target_include_directories(cpuallocater PRIVATE include)