#ifndef POO_REFINARIA_H
#define POO_REFINARIA_H
#include "Maquina.h"
class Refinaria : public Maquina {
    int progresso_ = 0;
    bool pronto_ = false;

  public:
    bool receber(Item *, long long) override;
    Refinaria(const Posicao &posicao, char direcao);
    Maquina *clone() const override;
    char tipo() const override;
    std::string nome() const override;
    void atuar(Fabrica &, long long) override;
    std::string configuracao() const override;
};
#endif
