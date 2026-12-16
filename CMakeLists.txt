cmake_minimum_required(VERSION 3.20)
project(poo_2627)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(poo_2627
    Agua.cpp
    Agua.h
    Analisador.cpp
    Analisador.h
    Comando.cpp
    Comando.h
    ComandoAjuda.cpp
    ComandoAjuda.h
    ComandoAtribui.cpp
    ComandoAtribui.h
    ComandoAvanca.cpp
    ComandoAvanca.h
    ComandoCarrega.cpp
    ComandoCarrega.h
    ComandoCompra.cpp
    ComandoCompra.h
    ComandoContrata.cpp
    ComandoContrata.h
    ComandoDespede.cpp
    ComandoDespede.h
    ComandoEstado.cpp
    ComandoEstado.h
    ComandoExecuta.cpp
    ComandoExecuta.h
    ComandoFabrica.cpp
    ComandoFabrica.h
    ComandoFim.cpp
    ComandoFim.h
    ComandoGrava.cpp
    ComandoGrava.h
    ComandoLposicao.cpp
    ComandoLposicao.h
    ComandoMelhora.cpp
    ComandoMelhora.h
    ComandoRecupera.cpp
    ComandoRecupera.h
    ComandoRoda.cpp
    ComandoRoda.h
    ComandoVende.cpp
    ComandoVende.h
    Cratera.cpp
    Cratera.h
    Deposito.cpp
    Deposito.h
    Ecra.cpp
    Ecra.h
    Fabrica.cpp
    Fabrica.h
    Gelo.cpp
    Gelo.h
    Interface.cpp
    Interface.h
    Item.cpp
    Item.h
    KitHabitat.cpp
    KitHabitat.h
    Lancador.cpp
    Lancador.h
    Maquina.cpp
    Maquina.h
    MaquinaComFila.cpp
    MaquinaComFila.h
    MinerioFerro.cpp
    MinerioFerro.h
    Oficina.cpp
    Oficina.h
    Perfuradora.cpp
    Perfuradora.h
    PlacaFerro.cpp
    PlacaFerro.h
    Posicao.cpp
    Posicao.h
    Refinaria.cpp
    Refinaria.h
    Reserva.cpp
    Reserva.h
    Settings.cpp
    Settings.h
    SilicioBruto.cpp
    SilicioBruto.h
    SilicioPuro.cpp
    SilicioPuro.h
    Silo.cpp
    Silo.h
    Solo.cpp
    Solo.h
    Terreno.cpp
    Terreno.h
    Transportador.cpp
    Transportador.h
    main.cpp
)

configure_file(mapa.txt mapa.txt COPYONLY)
configure_file(demo.txt demo.txt COPYONLY)
configure_file(linha.txt linha.txt COPYONLY)
