#ifndef POO_COMANDODESPEDE_H
#define POO_COMANDODESPEDE_H
#include "Comando.h"

class ComandoDespede : public Comando {
  private:
    int id_ = 0;
    static bool semMais(std::istream &p);
    static bool lerInteiro(std::istream &p, int &valor);

  public:
    bool validar(std::istream &parametros) override;
    bool executa(Fabrica &, const Interface &, std::ostream &) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
#endif
