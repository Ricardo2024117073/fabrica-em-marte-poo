#ifndef POO_GELO_H
#define POO_GELO_H
#include "Item.h"
class Gelo : public Item {
  public:
    Gelo *clone() const override;
    char simbolo() const override;
    std::string nome() const override;
    int valor() const override;
    Item *refinar() const override;
    char simboloDeposito() const override;
    std::string nomeDeposito() const override;
};
#endif
