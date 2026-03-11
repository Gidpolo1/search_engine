add_library(search_engine_lib
        ConverterJSON.cpp
        InvertedIndex.cpp
        SearchServer.cpp
)

target_include_directories(search_engine_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

add_executable(search_engine main.cpp)

target_link_libraries(search_engine PRIVATE search_engine_lib)