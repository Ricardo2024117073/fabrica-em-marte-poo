#ifndef POO_COMANDOESTADO_H
#define POO_COMANDOESTADO_H
#include "Comando.h"

class ComandoEstado : public Comando {
  private:

    static bool semMais(std::istream &p);

  public:
    bool validar(std::istream &parametros) override;
    bool executa(Fabrica &, const Interface &, std::ostream &) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
#endif
