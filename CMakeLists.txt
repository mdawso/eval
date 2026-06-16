cmake_minimum_required(VERSION 4.3)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(CMAKE_EXPORT_COMPILE_COMMANDS YES)
set(CMAKE_BUILD_TYPE Debug)

project(eval)

set(SOURCES src/Expression.cpp src/Lexer.cpp src/Parser.cpp src/main.cpp src/Expression.hpp src/Lexer.hpp src/Parser.hpp)

add_executable(${PROJECT_NAME} ${SOURCES})