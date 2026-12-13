cmake_minimum_required(VERSION 3.20)
project(poo_2627)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(poo_2627
    Comando.cpp
    Comando.h
    main.cpp
    Settings.h
    Fabrica.cpp
    Fabrica.h
    Posicao.cpp
    Posicao.h


    Lancador.cpp
    Lancador.h
    Maquina.cpp
    Maquina.h
    Oficina.cpp
    Oficina.h
    Perfuradora.cpp
    Perfuradora.h
    Refinaria.cpp
    Refinaria.h
    Silo.cpp
    Silo.h
    Transportador.cpp
    Transportador.h

    Agua.cpp
    Agua.h
    Gelo.cpp
    Gelo.h
    Item.cpp
    Item.h
    KitHabitat.cpp
    KitHabitat.h
    MinerioFerro.cpp
    MinerioFerro.h
    PlacaFerro.cpp
    PlacaFerro.h
    SilicioBruto.cpp
    SilicioBruto.h
    SilicioPuro.cpp
    SilicioPuro.h

    Cratera.cpp
    Cratera.h
    Deposito.cpp
    Deposito.h
    Solo.cpp
    Solo.h
    Terreno.cpp
    Terreno.h

    Ecra.cpp
    Ecra.h
    Interface.cpp
    Interface.h
)


configure_file(mapa.txt mapa.txt COPYONLY)
