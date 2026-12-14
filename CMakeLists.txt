cmake_minimum_required(VERSION 3.16)
project(vpd_lab2 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(vpd_lab2 main.c device.c timer.c)
add_executable(types types.c)
add_executable(arrays_exp arrays_exp.c)
add_executable(io_ops_reg io_ops_reg.c)
add_executable(preproc_std preproc_std.c)
add_executable(foreach foreach.cpp)
