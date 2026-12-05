cmake_minimum_required(VERSION 3.16)
project(orbital_station LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(orbital_station
    src/Module.cpp
    src/Station.cpp
    src/ModuleFactory.cpp
    src/main.cpp
)

target_include_directories(orbital_station PRIVATE include)