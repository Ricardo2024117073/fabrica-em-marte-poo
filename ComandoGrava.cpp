#include "ComandoGrava.h"

bool ComandoGrava::validar(std::istream &p) { return lerNome(p, nome_) && semMais(p); }

std::string ComandoGrava::sintaxe() const { return "grava <nome>"; }

std::string ComandoGrava::ajuda() const {
    return sintaxe() + "\nnome: identificador da copia."
                       "\nguarda em memoria todo o estado, sem associacoes engenheiro-maquina; substitui uma "
                       "copia com o mesmo nome."
                       "\nFalha: sem fabrica ou nome."
                       "\nExemplo: grava antes.";
}

bool ComandoGrava::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    std::string erro;
    if (!f.grava(nome_, erro))
        s << "Erro: " << erro << '\n';
    else
        i.mostrarFabrica(f, s);
    return true;
}

bool ComandoGrava::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoGrava::lerNome(std::istream &p, std::string &nome) {
    p >> std::ws;
    if (p.peek() == '"') {
        p.get();
        if (!std::getline(p, nome, '"') || p.eof())
            return false;
    } else if (!(p >> nome))
        return false;
    return nome.find_first_not_of(" \t\r\n") != std::string::npos;
}
