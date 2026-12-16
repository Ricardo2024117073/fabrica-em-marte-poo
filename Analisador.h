#ifndef POO_ANALISADOR_H
#define POO_ANALISADOR_H
#include "Comando.h"

class Analisador {
  public:
    static Comando *criar(const std::string &nome);
    static Comando *analisar(const std::string &linha, std::string &erro);
    static bool executarFluxo(std::istream &entrada, Fabrica &fabrica, const Interface &interface,
                              std::ostream &saida, bool interativo);
};
#endif
