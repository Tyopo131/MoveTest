cmake_minimum_required(VERSION 3.11)
project(MoveTest)
add_executable(MoveTest src/main.cpp)
set_target_properties(MoveTest PROPERTIES CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON)
