# CMake generated Testfile for 
# Source directory: /home/zhala/Projects/csvreader/csvtsv_parser
# Build directory: /home/zhala/Projects/csvreader/csvtsv_parser/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(basic_parser_test "/home/zhala/Projects/csvreader/csvtsv_parser/build/test_basic" "tests/sample.csv")
set_tests_properties(basic_parser_test PROPERTIES  WORKING_DIRECTORY "/home/zhala/Projects/csvreader/csvtsv_parser" _BACKTRACE_TRIPLES "/home/zhala/Projects/csvreader/csvtsv_parser/CMakeLists.txt;26;add_test;/home/zhala/Projects/csvreader/csvtsv_parser/CMakeLists.txt;0;")
add_test(basic_parser_testt "/home/zhala/Projects/csvreader/csvtsv_parser/build/test_basic" "tests/sample.tsv" "	")
set_tests_properties(basic_parser_testt PROPERTIES  WORKING_DIRECTORY "/home/zhala/Projects/csvreader/csvtsv_parser" _BACKTRACE_TRIPLES "/home/zhala/Projects/csvreader/csvtsv_parser/CMakeLists.txt;27;add_test;/home/zhala/Projects/csvreader/csvtsv_parser/CMakeLists.txt;0;")
