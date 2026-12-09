# CMake generated Testfile for 
# Source directory: /home/claude/magnetic-exciter-guitar
# Build directory: /home/claude/magnetic-exciter-guitar/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[mxg_core_tests]=] "/home/claude/magnetic-exciter-guitar/build/mxg_core_tests" "--reporter" "console" "--reporter" "junit::out=/home/claude/magnetic-exciter-guitar/build/core-tests.xml")
set_tests_properties([=[mxg_core_tests]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/claude/magnetic-exciter-guitar/CMakeLists.txt;48;add_test;/home/claude/magnetic-exciter-guitar/CMakeLists.txt;0;")
add_test([=[mxg_rt_tests]=] "/home/claude/magnetic-exciter-guitar/build/mxg_rt_tests")
set_tests_properties([=[mxg_rt_tests]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/claude/magnetic-exciter-guitar/CMakeLists.txt;52;add_test;/home/claude/magnetic-exciter-guitar/CMakeLists.txt;0;")
subdirs("_deps/catch2-build")
