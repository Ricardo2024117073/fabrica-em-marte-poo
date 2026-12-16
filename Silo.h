#ifndef POO_SILO_H
#define POO_SILO_H
#include "Maquina.h"
class Silo : public Maquina {
    Item **itens_ = nullptr;
    long long *entradas_ = nullptr;
    int total_ = 0;
    void limpar();
    void prepararRetirada(Item **&itens, long long *&entradas) const;
    void concluirRetirada(Item **itens, long long *entradas, bool destruirItem);
    int perda() const;

  public:
    int custoMelhoria() const override;
    Silo(const Posicao &posicao, char direcao);
    Silo(const Silo &outro);
    Silo &operator=(const Silo &outro);
    Maquina *clone() const override;
    ~Silo() override;
    char tipo() const override;
    std::string nome() const override;
    bool receber(Item *item, long long instante) override;
    void atuar(Fabrica &fabrica, long long instante) override;
    std::string conteudo() const override;
    std::string configuracao() const override;
};
#endif
