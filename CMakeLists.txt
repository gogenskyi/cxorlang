cmake_minimum_required(VERSION 4.4)
project(cxor)

set(CMAKE_CXX_STANDARD 26)

add_executable(cxor main.cpp
        lib/src/cxor.cpp
        lib/src/lexer.cpp
        lib/src/lexer.h
        lib/src/cxor.h
        lib/src/Tokens.h)
