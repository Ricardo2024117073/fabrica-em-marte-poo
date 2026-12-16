#ifndef POO_KITHABITAT_H
#define POO_KITHABITAT_H
#include "Item.h"
class KitHabitat : public Item {
  public:
    KitHabitat *clone() const override;
    char simbolo() const override;
    std::string nome() const override;
    int valor() const override;
};
#endif
