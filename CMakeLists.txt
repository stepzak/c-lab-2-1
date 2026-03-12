cmake_minimum_required(VERSION 3.30)
project(c_lab_trees_1 C)

set(CMAKE_C_STANDARD 23)

add_executable(c_lab_trees_1 main.c
        tree.h
        tree.c
        stack.h
        stack_tree.c
        stack_tree.h)
