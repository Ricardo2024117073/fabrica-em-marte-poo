#ifndef POO_SOLO_H
#define POO_SOLO_H
#include "Terreno.h"
class Solo : public Terreno {
  public:
    Terreno *clone() const override;
    char simbolo() const override;
    std::string descricao() const override;
};
#endif
