include(FetchContent)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.16.0.zip
)

FetchContent_MakeAvailable(googletest)

add_executable(cxor_tests
        test.cpp
)

target_link_libraries(cxor_tests PRIVATE
        cxor_lib
        GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(cxor_tests)