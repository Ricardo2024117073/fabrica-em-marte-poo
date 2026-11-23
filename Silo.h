#ifndef POO_SILO_H
#define POO_SILO_H
#include "Maquina.h"
class Silo : public Maquina {
    struct No {
        Item* item;
        long long entrada;
        No* seguinte;
    };
    No* primeiro_ = nullptr;
    No* ultimo_ = nullptr;
    void retirarPrimeiro(bool destruirItem);
public:
    Silo(const Posicao& posicao, char direcao);
    Silo(const Silo& outro);
    Silo& operator=(const Silo& outro);
    Maquina* clone() const override;
    ~Silo() override;
    char tipo() const override;
    std::string nome() const override;
    bool receber(Item* item, long long instante) override;
    void atuar(Fabrica& fabrica, long long instante) override;
    std::string conteudo() const override;
    std::string configuracao() const override;
};
#endif
