cmake_minimum_required(VERSION 4.4)
project(placement_queens_ C)

set(CMAKE_C_STANDARD 11)

add_executable(placement_queens_ main.c
        func_decision.c
        func_decision.h)
