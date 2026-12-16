#ifndef POO_SILICIOPURO_H
#define POO_SILICIOPURO_H
#include "Item.h"
class SilicioPuro : public Item {
  public:
    SilicioPuro *clone() const override;
    char simbolo() const override;
    std::string nome() const override;
    int valor() const override;
};
#endif
