#ifndef POO_OFICINA_H
#define POO_OFICINA_H
#include "Maquina.h"
class Oficina : public Maquina {
    int placas_ = 0, silicio_ = 0, agua_ = 0, kits_ = 0, progresso_ = 0;
    int periodo() const;
    bool completa() const;

  public:
    std::string conteudo() const override;
    bool receber(Item *, long long) override;
    int custoMelhoria() const override;
    Oficina(const Posicao &posicao, char direcao);
    Maquina *clone() const override;
    char tipo() const override;
    std::string nome() const override;
    void atuar(Fabrica &, long long) override;
    std::string configuracao() const override;
};
#endif
