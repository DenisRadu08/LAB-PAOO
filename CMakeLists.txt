cmake_minimum_required(VERSION 3.10)
project(TemaCPP_Football VERSION 3.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(Threads REQUIRED)

include_directories(include)

add_executable(football_app
    src/main.cpp
    src/FootballTeam.cpp
)

target_link_libraries(football_app PRIVATE Threads::Threads)