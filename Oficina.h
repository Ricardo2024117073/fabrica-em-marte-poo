#ifndef POO_OFICINA_H
#define POO_OFICINA_H
#include "Maquina.h"
class Oficina : public Maquina {
public:
    Oficina(const Posicao& posicao, char direcao);
    Maquina* clone() const override;
    char tipo() const override;
    std::string nome() const override;
    void atuar(Fabrica&, long long) override;
    std::string configuracao() const override;
};
#endif
