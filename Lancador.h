#ifndef POO_LANCADOR_H
#define POO_LANCADOR_H
#include "Maquina.h"
class Lancador : public Maquina {
    int perda() const;
    int carga_ = 0;

  public:
    bool receber(Item *, long long) override;
    int custoMelhoria() const override;
    Lancador(const Posicao &posicao, char direcao);
    Maquina *clone() const override;
    char tipo() const override;
    std::string nome() const override;
    void atuar(Fabrica &, long long) override;
    std::string configuracao() const override;
};
#endif
