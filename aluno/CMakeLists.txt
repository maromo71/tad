cmake_minimum_required(VERSION 3.31)
project(aluno C)

set(CMAKE_C_STANDARD 11)

add_executable(aluno app.c
        aluno.c
        aluno.h)
