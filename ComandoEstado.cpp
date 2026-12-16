#include "ComandoEstado.h"

bool ComandoEstado::validar(std::istream &p) { return semMais(p); }

std::string ComandoEstado::sintaxe() const { return "estado"; }

std::string ComandoEstado::ajuda() const {
    return sintaxe() +
           "\nSem parametros."
           "\nLista instante, creditos, maquinas, conteudo, configuracao, engenheiros e totais enviados."
           "\nFalha: se a fabrica ainda nao foi criada."
           "\nExemplo: estado.";
}

bool ComandoEstado::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    (void)i;
    f.estado(s);
    return true;
}

bool ComandoEstado::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}
