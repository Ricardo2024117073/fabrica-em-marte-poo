#ifndef POO_COMANDOMELHORA_H
#define POO_COMANDOMELHORA_H
#include "Comando.h"

class ComandoMelhora : public Comando {
  private:
    Posicao posicao_;
    static bool semMais(std::istream &p);
    static bool lerPosicao(std::istream &p, Posicao &posicao);

  public:
    bool validar(std::istream &parametros) override;
    bool executa(Fabrica &, const Interface &, std::ostream &) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
#endif
