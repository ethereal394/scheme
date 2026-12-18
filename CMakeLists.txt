cmake_minimum_required(VERSION 3.13)
project(scheme LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(SCHEME_BUILD_TESTS "Build Scheme test executables by default" OFF)

include(cmake/TestSolution.cmake)
include(cmake/FindCatch.cmake)
add_subdirectory(allocations_checker)

set(SCHEME_COMMON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/common")

add_subdirectory(tokenizer)
add_subdirectory(parser)
add_subdirectory(basic)
add_subdirectory(advanced)
add_subdirectory(tidy)

if(NOT SCHEME_BUILD_TESTS)
    set_target_properties(
        contrib_catch_main
        allocations_checker
        test_scheme_tokenizer
        test_scheme_parser
        test_scheme_basic
        test_scheme_advanced
        test_scheme_tidy
        PROPERTIES EXCLUDE_FROM_ALL TRUE
    )
endif()
