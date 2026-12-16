#include "ComandoRecupera.h"

bool ComandoRecupera::validar(std::istream &p) { return lerNome(p, nome_) && semMais(p); }

std::string ComandoRecupera::sintaxe() const { return "recupera <nome>"; }

std::string ComandoRecupera::ajuda() const {
    return sintaxe() + "\nnome: identificador da copia."
                       "\nrecupera o estado guardado, com engenheiros livres, sem eliminar a copia."
                       "\nFalha: sem fabrica ou com copia inexistente."
                       "\nExemplo: recupera antes.";
}

bool ComandoRecupera::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    std::string erro;
    if (!f.recupera(nome_, erro))
        s << "Erro: " << erro << '\n';
    else
        i.mostrarFabrica(f, s);
    return true;
}

bool ComandoRecupera::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoRecupera::lerNome(std::istream &p, std::string &nome) {
    p >> std::ws;
    if (p.peek() == '"') {
        p.get();
        if (!std::getline(p, nome, '"') || p.eof())
            return false;
    } else if (!(p >> nome))
        return false;
    return nome.find_first_not_of(" \t\r\n") != std::string::npos;
}
