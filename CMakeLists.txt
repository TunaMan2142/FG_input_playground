cmake_minimum_required(VERSION 3.21)
project(FG)
add_executable(display)
target_sources(display
PRIVATE
 main.cpp func.h
)
