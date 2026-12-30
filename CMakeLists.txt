cmake_minimum_required(VERSION 3.16)

project(cxor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(
        $<$<CONFIG:Debug>:-O0>
        $<$<CONFIG:Debug>:-g>
)

add_subdirectory(lib)

add_executable(cxor
        main.cpp
)

target_link_libraries(cxor PRIVATE cxor_lib)

enable_testing()
add_subdirectory(tests)