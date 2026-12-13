#ifndef POO_PERFURADORA_H
#define POO_PERFURADORA_H
#include "Maquina.h"
class Perfuradora : public Maquina {
    int progresso_ = 0;
public:
    Perfuradora(const Posicao& posicao, char direcao);
    Maquina* clone() const override;
    char tipo() const override;
    std::string nome() const override;
    void atuar(Fabrica& fabrica, long long instante) override;
    std::string configuracao() const override;
};
#endif
