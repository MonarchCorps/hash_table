cmake_minimum_required(VERSION 4.2)
project(hash_table C)

set(CMAKE_C_STANDARD 11)

add_executable(hash_table main.c
        hashtable.c
        hashtable.h)
