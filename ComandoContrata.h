#ifndef POO_COMANDOCONTRATA_H
#define POO_COMANDOCONTRATA_H
#include "Comando.h"

class ComandoContrata : public Comando {
  private:
    std::string nome_;
    static bool semMais(std::istream &p);
    static bool lerNome(std::istream &p, std::string &nome);

  public:
    bool validar(std::istream &parametros) override;
    bool executa(Fabrica &, const Interface &, std::ostream &) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
#endif
