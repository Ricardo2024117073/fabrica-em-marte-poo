#ifndef POO_COMANDORODA_H
#define POO_COMANDORODA_H
#include "Comando.h"

class ComandoRoda : public Comando {
  private:
    Posicao posicao_;
    char direcao_ = 0;
    static bool semMais(std::istream &p);
    static bool lerPosicao(std::istream &p, Posicao &posicao);
    static bool lerDirecao(std::istream &p, char &direcao);

  public:
    bool validar(std::istream &parametros) override;
    bool executa(Fabrica &, const Interface &, std::ostream &) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
#endif
