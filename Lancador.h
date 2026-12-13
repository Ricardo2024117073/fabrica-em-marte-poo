#ifndef POO_LANCADOR_H
#define POO_LANCADOR_H
#include "Maquina.h"
class Lancador : public Maquina {
public:
    Lancador(const Posicao& posicao, char direcao);
    Maquina* clone() const override;
    char tipo() const override;
    std::string nome() const override;
    void atuar(Fabrica&, long long) override;
    std::string configuracao() const override;
};
#endif
