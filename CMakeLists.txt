cmake_minimum_required(VERSION 3.30)
project(c_lab_trees_1 C)

set(CMAKE_C_STANDARD 23)

add_executable(c_lab_trees_1 main.c
        tree.h
        stack.h
        stack_int.h
        stack_int.c
        tree_double.c
        tree_double.h
)
