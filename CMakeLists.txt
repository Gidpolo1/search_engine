cmake_minimum_required(VERSION 3.14)
project(search_engine)

set(CMAKE_CXX_STANDARD 17)

if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(gtest_disable_pthreads ON)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(search_engine
        main.cpp
        src/ConverterJSON.cpp
        src/InvertedIndex.cpp
        src/SearchServer.cpp
)

add_executable(search_engine_test
        tests/tests.cpp
        src/InvertedIndex.cpp
        src/SearchServer.cpp
)

target_include_directories(search_engine PRIVATE include)
target_include_directories(search_engine_test PRIVATE include)

target_link_libraries(search_engine_test PRIVATE gtest_main)

include(GoogleTest)
gtest_discover_tests(search_engine_test)