#include "ComandoDespede.h"
#include <sstream>

bool ComandoDespede::validar(std::istream &p) { return lerInteiro(p, id_) && id_ > 0 && semMais(p); }

std::string ComandoDespede::sintaxe() const { return "despede <id>"; }

std::string ComandoDespede::ajuda() const {
    return sintaxe() + "\nid: inteiro positivo do engenheiro."
                       "\nremove o engenheiro e o seu salario."
                       "\nFalha: sem fabrica ou com ID inexistente."
                       "\nExemplo: despede 2.";
}

bool ComandoDespede::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    std::string erro;
    if (!f.despede(id_, erro))
        s << "Erro: " << erro << '\n';
    else
        i.mostrarFabrica(f, s);
    return true;
}

bool ComandoDespede::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoDespede::lerInteiro(std::istream &p, int &valor) {
    std::string texto;
    if (!(p >> texto))
        return false;
    std::istringstream numero(texto);
    char extra;
    return (numero >> valor) && !(numero >> extra);
}
