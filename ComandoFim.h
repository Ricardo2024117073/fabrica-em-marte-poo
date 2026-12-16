#ifndef POO_COMANDOFIM_H
#define POO_COMANDOFIM_H
#include "Comando.h"

class ComandoFim : public Comando {
  private:

    static bool semMais(std::istream &p);

  public:
    bool validar(std::istream &parametros) override;
    bool executa(Fabrica &, const Interface &, std::ostream &) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override;
};
#endif
