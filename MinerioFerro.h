#ifndef POO_MINERIOFERRO_H
#define POO_MINERIOFERRO_H
#include "Item.h"
class MinerioFerro : public Item {
  public:
    MinerioFerro *clone() const override;
    char simbolo() const override;
    std::string nome() const override;
    int valor() const override;
    Item *refinar() const override;
    char simboloDeposito() const override;
    std::string nomeDeposito() const override;
};
#endif
