#ifndef POO_CRATERA_H
#define POO_CRATERA_H
#include "Terreno.h"
class Cratera : public Terreno {
  public:
    Terreno *clone() const override;
    char simbolo() const override;
    std::string descricao() const override;
    bool permiteMaquina() const override;
};
#endif
