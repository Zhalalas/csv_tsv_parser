cmake_minimum_required(VERSION 3.16)
project(csvtsv_parser VERSION 0.1.0 LANGUAGES C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_library(csvtsv SHARED
    src/parser.c
    src/reader.c
    src/splitter.c
    src/memory.c
    src/utils.c
)

target_include_directories(csvtsv PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_options(csvtsv PRIVATE -Wall -Wextra -Wpedantic)
add_executable(example_read examples/example_read_file.c)
target_link_libraries(example_read PRIVATE csvtsv)

add_executable(test_basic tests/test_basic.c)
target_link_libraries(test_basic PRIVATE csvtsv)
enable_testing()

# Pass the sample input file as an explicit argument so the test works from any build directory.
add_test(NAME basic_parser_test COMMAND test_basic tests/sample.csv)
add_test(NAME basic_parser_testt COMMAND test_basic tests/sample.tsv "\t")

# Ensure the test runs with a working directory where the sample data path is valid.
# The test expects to find the sample file at "tests/data/sample.csv" relative to the
# parser module root (csvtsv_parser).
set_tests_properties(basic_parser_test PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
set_tests_properties(basic_parser_testt PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")