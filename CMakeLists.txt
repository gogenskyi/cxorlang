cmake_minimum_required(VERSION 3.16)

project(cxor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(lib)

add_executable(cxor
        main.cpp
)

target_link_libraries(cxor PRIVATE cxor_lib)

set(CMAKE_BUILD_TYPE Debug)

add_compile_options(
        $<$<CONFIG:Debug>:-O0>
        $<$<CONFIG:Debug>:-g>
)