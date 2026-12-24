cmake_minimum_required(VERSION 3.20)
project(complex LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(complex main.cpp complex.hpp)

if(MSVC)
    target_compile_options(complex PRIVATE /W4 /permissive-)
else()
    target_compile_options(complex PRIVATE -Wall -Wextra)
endif()
