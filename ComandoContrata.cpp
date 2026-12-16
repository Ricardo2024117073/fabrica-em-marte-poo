#include "ComandoContrata.h"

bool ComandoContrata::validar(std::istream &p) { return lerNome(p, nome_) && semMais(p); }

std::string ComandoContrata::sintaxe() const { return "contrata <nome>"; }

std::string ComandoContrata::ajuda() const {
    return sintaxe() + "\nnome: nome do engenheiro; pode repetir-se."
                       "\ncontrata, paga o custo e atribui ID unico."
                       "\nFalha: sem fabrica, nome ou creditos."
                       "\nExemplo: contrata joaquim.";
}

bool ComandoContrata::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    std::string erro;
    if (!f.contrata(nome_, erro))
        s << "Erro: " << erro << '\n';
    else
        i.mostrarFabrica(f, s);
    return true;
}

bool ComandoContrata::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoContrata::lerNome(std::istream &p, std::string &nome) {
    p >> std::ws;
    if (p.peek() == '"') {
        p.get();
        if (!std::getline(p, nome, '"') || p.eof())
            return false;
    } else if (!(p >> nome))
        return false;
    return nome.find_first_not_of(" \t\r\n") != std::string::npos;
}
