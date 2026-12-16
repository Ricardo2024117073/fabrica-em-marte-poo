#include "ComandoFim.h"

bool ComandoFim::validar(std::istream &p) { return semMais(p); }

std::string ComandoFim::sintaxe() const { return "fim"; }

std::string ComandoFim::ajuda() const {
    return sintaxe() + "\nSem parametros."
                       "\nTermina a sessao, incluindo ficheiros executa encadeados."
                       "\nOs destrutores libertam maquinas, itens, filas e arrays."
                       "\nFalha: se forem escritos parametros adicionais."
                       "\nExemplo: fim.";
}

bool ComandoFim::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    (void)f;
    (void)i;
    s << "Fim.\n";
    return false;
}

bool ComandoFim::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}
bool ComandoFim::precisaFabrica() const { return false; }
