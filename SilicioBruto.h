#ifndef POO_SILICIOBRUTO_H
#define POO_SILICIOBRUTO_H
#include "Item.h"
class SilicioBruto : public Item {
  public:
    SilicioBruto *clone() const override;
    char simbolo() const override;
    std::string nome() const override;
    int valor() const override;
    Item *refinar() const override;
    char simboloDeposito() const override;
    std::string nomeDeposito() const override;
};
#endif
