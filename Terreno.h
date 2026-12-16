#ifndef POO_TERRENO_H
#define POO_TERRENO_H
#include "Item.h"
#include <string>
class Terreno {
  public:
    virtual ~Terreno();
    virtual Terreno *clone() const = 0;
    virtual char simbolo() const = 0;
    virtual std::string descricao() const = 0;
    virtual bool permiteMaquina() const;
    virtual int quantidade() const;
    virtual bool deposito() const;
    virtual Item *extrair();
    static bool simboloMapaValido(char simbolo);
};
#endif
