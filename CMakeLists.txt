cmake_minimum_required(VERSION 4.3)
project(INF155_TP2 C)

set(CMAKE_C_STANDARD 11)

include_directories(.)
include_directories(__MACOSX)

add_executable(INF155_TP2
        __MACOSX/._atelier.c
        __MACOSX/._atelier.h
        __MACOSX/._commande.c
        __MACOSX/._commande.h
        __MACOSX/._fichiers.c
        __MACOSX/._fichiers.h
        __MACOSX/._interface.c
        __MACOSX/._interface.h
        __MACOSX/._lecture.c
        __MACOSX/._lecture.h
        __MACOSX/._main.c
        __MACOSX/._simulation.c
        __MACOSX/._simulation.h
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
