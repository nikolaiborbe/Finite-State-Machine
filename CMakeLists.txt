cmake_minimum_required(VERSION 3.16)
project(FSM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Explicitly list all source files
set(SOURCES
    src/main.cpp
    src/fsm/valves.cpp
    # src/driver/driver.cpp
    src/fsm/fsm.cpp
    # src/fsm/logger/Logger.cpp
)

add_executable(FSM ${SOURCES})

target_include_directories(FSM PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
