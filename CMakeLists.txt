cmake_minimum_required(VERSION 3.16)
project(cpp-plan-exec LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/main.cpp
    src/lexer.cpp
    src/parser.cpp
    src/executor.cpp
)

add_executable(executor ${SOURCES})

target_include_directories(executor PRIVATE src)
