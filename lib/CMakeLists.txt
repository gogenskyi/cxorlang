cmake_minimum_required(VERSION 3.16)

project(cxor_lib LANGUAGES CXX)

add_library(cxor_lib STATIC
        src/cxor.cpp
)

target_include_directories(cxor_lib PUBLIC include)

target_compile_features(cxor_lib PUBLIC cxx_std_26)