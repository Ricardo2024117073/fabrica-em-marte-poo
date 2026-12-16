#ifndef POO_COMANDOLPOSICAO_H
#define POO_COMANDOLPOSICAO_H
#include "Comando.h"

class ComandoLposicao : public Comando {
  private:
    Posicao posicao_;
    int raio_ = 0;
    static bool semMais(std::istream &p);
    static bool lerInteiro(std::istream &p, int &valor);
    static bool inteiroOpcional(std::istream &p, int &valor, int padrao);
    static bool lerPosicao(std::istream &p, Posicao &posicao);

  public:
    bool validar(std::istream &parametros) override;
    bool executa(Fabrica &, const Interface &, std::ostream &) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
#endif
