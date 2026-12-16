#ifndef POO_PERFURADORA_H
#define POO_PERFURADORA_H
#include "MaquinaComFila.h"
class Perfuradora : public MaquinaComFila {
    int progresso_ = 0;
    int perda() const;

  public:
    int custoMelhoria() const override;
    Perfuradora(const Posicao &posicao, char direcao);
    Maquina *clone() const override;
    char tipo() const override;
    std::string nome() const override;
    void atuar(Fabrica &fabrica, long long instante) override;
    std::string configuracao() const override;
};
#endif
