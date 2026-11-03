#ifndef POO_2627_INTERFACE_H
#define POO_2627_INTERFACE_H

#include <iosfwd>
#include "Fabrica.h"

class Interface {
public:
    void mostrarFabrica(const Fabrica& fabrica, std::ostream& saida) const;
    void listarTerreno(const Fabrica& fabrica, const Posicao& centro,
                      int raio, std::ostream& saida) const;
    void mostrarMenu(std::ostream& saida) const;
};

#endif
