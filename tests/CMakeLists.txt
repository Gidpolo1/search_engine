include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(gtest_disable_pthreads ON)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(search_engine_test tests.cpp)

target_link_libraries(search_engine_test PRIVATE gtest_main search_engine_lib)

include(GoogleTest)
gtest_discover_tests(search_engine_test)