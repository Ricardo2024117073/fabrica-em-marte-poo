#ifndef POO_COMANDOCARREGA_H
#define POO_COMANDOCARREGA_H
#include "Comando.h"

class ComandoCarrega : public Comando {
  private:
    std::string ficheiro_;
    static bool semMais(std::istream &p);
    static bool lerNome(std::istream &p, std::string &nome);

  public:
    bool validar(std::istream &parametros) override;
    bool executa(Fabrica &, const Interface &, std::ostream &) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override;
};
#endif
