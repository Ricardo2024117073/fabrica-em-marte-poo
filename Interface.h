#ifndef POO_2627_INTERFACE_H
#define POO_2627_INTERFACE_H

#include "Fabrica.h"
#include <iostream>

class Interface {
  public:
    void mostrarFabrica(const Fabrica &fabrica, std::ostream &saida) const;
    void listarTerreno(const Fabrica &fabrica,
                       const Posicao &centro, // desenha os detalhes de terrenos consultadas numa dada area
                       int raio, std::ostream &saida) const;
    void mostrarMenu(std::ostream &saida) const; // imprime no ecra o menu de instruçoes inicial
};

#endif
