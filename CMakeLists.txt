cmake_minimum_required(VERSION 3.20)
project(poo_2627)

set(CMAKE_CXX_STANDARD 17)

add_executable(poo_2627
        Item.cpp
        Item.h
        Maquina.cpp
        Maquina.h
        Silo.cpp
        Silo.h
        main.cpp
        Settings.h
        Ecra.cpp
        Ecra.h
        Posicao.cpp
        Posicao.h
        Terreno.cpp
        Terreno.h
        Fabrica.cpp
        Fabrica.h
        Interface.cpp
        Interface.h
        Comando.cpp
        Comando.h)

configure_file(mapa.txt mapa.txt COPYONLY)
