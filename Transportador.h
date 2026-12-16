#ifndef POO_TRANSPORTADOR_H
#define POO_TRANSPORTADOR_H
#include "MaquinaComFila.h"
class Transportador : public MaquinaComFila {
  public:
    Transportador(const Posicao &posicao, char direcao);
    Maquina *clone() const override;
    char tipo() const override;
    std::string nome() const override;
    char simbolo() const override;
    bool receber(Item *item, long long instante) override;
    void atuar(Fabrica &fabrica, long long instante) override;
};
#endif
