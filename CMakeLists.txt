cmake_minimum_required(VERSION 3.20)

project(DWindCommander
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(DWindCommander
    src/main.cpp
    src/file_system/file_system.cpp
    src/commands/commands.cpp
)

target_include_directories(DWindCommander PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)