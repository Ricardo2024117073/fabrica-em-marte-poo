#ifndef POO_PLACAFERRO_H
#define POO_PLACAFERRO_H
#include "Item.h"
class PlacaFerro : public Item {
  public:
    PlacaFerro *clone() const override;
    char simbolo() const override;
    std::string nome() const override;
    int valor() const override;
};
#endif
