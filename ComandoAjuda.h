#ifndef POO_COMANDOAJUDA_H
#define POO_COMANDOAJUDA_H
#include "Comando.h"

class ComandoAjuda : public Comando {
  private:
    std::string comando_;
    static bool semMais(std::istream &p);
    static bool nomeOpcional(std::istream &p, std::string &nome);

  public:
    bool validar(std::istream &parametros) override;
    bool executa(Fabrica &, const Interface &, std::ostream &) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override;
};
#endif
