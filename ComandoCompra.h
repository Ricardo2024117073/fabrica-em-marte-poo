#ifndef POO_COMANDOCOMPRA_H
#define POO_COMANDOCOMPRA_H
#include "Comando.h"

class ComandoCompra : public Comando {
  private:
    char tipo_ = 0, direcao_ = 0;
    Posicao posicao_;
    static bool semMais(std::istream &p);
    static bool lerPosicao(std::istream &p, Posicao &posicao);
    static bool lerDirecao(std::istream &p, char &direcao);
    static bool lerTipo(std::istream &p, char &tipo);

  public:
    bool validar(std::istream &parametros) override;
    bool executa(Fabrica &, const Interface &, std::ostream &) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
#endif
