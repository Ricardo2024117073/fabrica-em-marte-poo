#include "ComandoCarrega.h"

bool ComandoCarrega::validar(std::istream &p) { return lerNome(p, ficheiro_) && semMais(p); }

std::string ComandoCarrega::sintaxe() const { return "carrega <ficheiro>"; }

std::string ComandoCarrega::ajuda() const {
    return sintaxe() + "\nficheiro: caminho do mapa (entre aspas se tiver espacos)."
                       "\nCria a fabrica do mapa."
                       "\nFalha: se ja existe fabrica, o ficheiro nao abre ou o formato e invalido."
                       "\nExemplo: carrega mapa.txt.";
}

bool ComandoCarrega::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    std::string erro;
    if (f.carregarFicheiro(ficheiro_, erro))
        i.mostrarFabrica(f, s);
    else
        s << "Erro: " << erro << '\n';
    return true;
}

bool ComandoCarrega::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoCarrega::lerNome(std::istream &p, std::string &nome) {
    p >> std::ws;
    if (p.peek() == '"') {
        p.get();
        if (!std::getline(p, nome, '"') || p.eof())
            return false;
    } else if (!(p >> nome))
        return false;
    return nome.find_first_not_of(" \t\r\n") != std::string::npos;
}
bool ComandoCarrega::precisaFabrica() const { return false; }
