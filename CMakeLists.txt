cmake_minimum_required(VERSION 3.16)
project(SortingAlgorithms LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SORTING_SOURCES
    sorting/src/insertion_sort.cpp
    sorting/src/selection_sort.cpp
    sorting/src/exchange_sort.cpp
    sorting/src/bubble_sort.cpp
    sorting/src/optimized_bubble_sort.cpp
    sorting/src/binary_insertion_sort.cpp
    sorting/src/shaker_sort.cpp
    sorting/src/shell_sort.cpp
    sorting/src/quick_sort.cpp
)

add_library(sorting ${SORTING_SOURCES})
target_include_directories(sorting PUBLIC ${CMAKE_SOURCE_DIR}/sorting/include)

add_library(two_phase_merge_sort
    sorting/src/two_phase_merge_sort.cpp
)
target_include_directories(two_phase_merge_sort PUBLIC ${CMAKE_SOURCE_DIR}/sorting/include)

add_library(one_phase_merge_sort
    sorting/src/one_phase_merge_sort.cpp
)
target_include_directories(one_phase_merge_sort PUBLIC ${CMAKE_SOURCE_DIR}/sorting/include)

add_library(natural_merge_sort
    sorting/src/natural_merge_sort.cpp
)
target_include_directories(natural_merge_sort PUBLIC ${CMAKE_SOURCE_DIR}/sorting/include)

include(CTest)
enable_testing()

set(GTEST_LIBS "")
if(EXISTS "${CMAKE_SOURCE_DIR}/third_party/googletest/CMakeLists.txt")
    message(STATUS "Using local GoogleTest")
    add_subdirectory("${CMAKE_SOURCE_DIR}/third_party/googletest" EXCLUDE_FROM_ALL)
    set(GTEST_LIBS GTest::gtest GTest::gtest_main)
else()
    message(STATUS "Fetching GoogleTest via FetchContent")
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/release-1.14.0.zip
    )
    
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    set(GTEST_LIBS GTest::gtest GTest::gtest_main)
endif()

set(TEST_SOURCES
    tests/test_insertion_sort.cpp
    tests/test_selection_sort.cpp
    tests/test_exchange_sort.cpp
    tests/test_bubble_sort.cpp
    tests/test_optimized_bubble_sort.cpp
    tests/test_binary_insertion_sort.cpp
    tests/test_shaker_sort.cpp
    tests/test_shell_sort.cpp
    tests/test_quick_sort.cpp
    tests/test_two_phase_merge_sort.cpp
    tests/test_one_phase_merge_sort.cpp
    tests/test_natural_merge_sort.cpp
)

add_executable(runTests ${TEST_SOURCES})
target_include_directories(runTests PRIVATE
    ${CMAKE_SOURCE_DIR}/sorting/include
    ${CMAKE_SOURCE_DIR}/tests
)

target_link_libraries(runTests PRIVATE
    sorting
    two_phase_merge_sort
    one_phase_merge_sort
    natural_merge_sort
    ${GTEST_LIBS}
)

add_test(NAME SortingTests COMMAND runTests)
