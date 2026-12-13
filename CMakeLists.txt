cmake_minimum_required(VERSION 3.16)
project(SS004_Git_Tetris LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(tetris src/main.cpp)

include(CTest)
if(BUILD_TESTING)
	add_executable(block_tests tests/blocks_test.cpp)
	target_include_directories(block_tests PRIVATE src)
	add_test(NAME block_tests COMMAND block_tests)

	add_executable(board_tests tests/board_tests.cpp)
	target_include_directories(board_tests PRIVATE src)
	add_test(NAME board_tests COMMAND board_tests)
endif()
