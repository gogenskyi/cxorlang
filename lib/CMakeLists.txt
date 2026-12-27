add_library(cxor_lib STATIC
        src/cxor.cpp
        src/lexer.cpp
        src/utils/helpers.h
)

target_include_directories(cxor_lib PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(cxor_lib PUBLIC cxx_std_26)

target_compile_options(cxor_lib PRIVATE
        $<$<CONFIG:Debug>:-g>
        $<$<CONFIG:Debug>:-O0>
)