cmake_minimum_required(VERSION 4.3)
project(INF155_TP2 C)

set(CMAKE_C_STANDARD 11)

include_directories(.)
include_directories(__MACOSX)

add_executable(INF155_TP2
        atelier.c
        atelier.h
        commande.c
        commande.h
        fichiers.c
        fichiers.h
        interface.c
        interface.h
        lecture.c
        lecture.h
        main.c
        simulation.c
        simulation.h)
