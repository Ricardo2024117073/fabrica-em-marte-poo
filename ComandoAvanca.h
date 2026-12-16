#ifndef POO_COMANDOAVANCA_H
#define POO_COMANDOAVANCA_H
#include "Comando.h"

class ComandoAvanca : public Comando {
  private:
    int numero_ = 1;
    static bool semMais(std::istream &p);
    static bool lerInteiro(std::istream &p, int &valor);
    static bool inteiroOpcional(std::istream &p, int &valor, int padrao);

  public:
    bool validar(std::istream &parametros) override;
    bool executa(Fabrica &, const Interface &, std::ostream &) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
#endif
