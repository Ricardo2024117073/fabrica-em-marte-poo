#include "ComandoAvanca.h"
#include <sstream>

bool ComandoAvanca::validar(std::istream &p) {
    return inteiroOpcional(p, numero_, 1) && numero_ > 0 && semMais(p);
}

std::string ComandoAvanca::sintaxe() const { return "avanca [n]"; }

std::string ComandoAvanca::ajuda() const {
    return sintaxe() + "\nn: inteiro positivo, por omissao 1."
                       "\nAvanca um instante de cada vez, chama as maquinas e apresenta o ecra em cada passo."
                       "\nFalha: sem fabrica, com n invalido ou se o contador esgotar."
                       "\nExemplo: avanca 10.";
}

bool ComandoAvanca::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    for (int n = 0; n < numero_; ++n) {
        std::string erro;
        if (!f.avancar(erro)) {
            s << "Erro: " << erro << '\n';
            break;
        }
        i.mostrarFabrica(f, s);
    }
    return true;
}

bool ComandoAvanca::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoAvanca::lerInteiro(std::istream &p, int &valor) {
    std::string texto;
    if (!(p >> texto))
        return false;
    std::istringstream numero(texto);
    char extra;
    return (numero >> valor) && !(numero >> extra);
}

bool ComandoAvanca::inteiroOpcional(std::istream &p, int &valor, int padrao) {
    p >> std::ws;
    if (p.eof()) {
        valor = padrao;
        return true;
    }
    return lerInteiro(p, valor);
}
