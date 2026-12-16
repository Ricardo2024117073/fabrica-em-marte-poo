#ifndef POO_COMANDO_H
#define POO_COMANDO_H
#include "Fabrica.h"
#include "Interface.h"
#include <iostream>
#include <string>

class Comando {
  public:
    virtual ~Comando();
    virtual bool validar(std::istream &parametros) = 0;
    virtual bool executa(Fabrica &, const Interface &, std::ostream &) = 0;
    virtual std::string sintaxe() const = 0;
    virtual std::string ajuda() const = 0;
    virtual bool precisaFabrica() const;
};
#endif
