#ifndef POO_COMANDOFABRICA_H
#define POO_COMANDOFABRICA_H
#include "Comando.h"

class ComandoFabrica : public Comando {
  private:
    int linhas_ = 0, colunas_ = 0;
    static bool semMais(std::istream &p);
    static bool lerInteiro(std::istream &p, int &valor);

  public:
    bool validar(std::istream &parametros) override;
    bool executa(Fabrica &, const Interface &, std::ostream &) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override;
};
#endif
