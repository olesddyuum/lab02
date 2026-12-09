cmake_minimum_required(VERSION 3.16)
project(lab02 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(types types.c)
add_executable(overflow overflow.c)
add_executable(pointers pointers.c)
add_executable(arrays arrays.c)
add_executable(strings strings.c)
