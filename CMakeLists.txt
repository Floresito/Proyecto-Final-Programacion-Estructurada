cmake_minimum_required(VERSION 3.22)

project(untitled C)

set(CMAKE_C_STANDARD 11)

add_executable(pia main.c
        empleados.c
        funciones_utiles.c
        funciones_utiles.h
        login.c
        login_append.c
        menu.c
        nominas.c
        proyectos.c
        reportes.c)
