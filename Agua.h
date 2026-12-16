#ifndef POO_AGUA_H
#define POO_AGUA_H
#include "Item.h"
class Agua : public Item {
  public:
    Agua *clone() const override;
    char simbolo() const override;
    std::string nome() const override;
    int valor() const override;
};
#endif
