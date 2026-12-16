#include "ComandoExecuta.h"
#include "Analisador.h"
#include <fstream>

bool ComandoExecuta::validar(std::istream &p) { return lerNome(p, ficheiro_) && semMais(p); }

std::string ComandoExecuta::sintaxe() const { return "executa <ficheiro>"; }

std::string ComandoExecuta::ajuda() const {
    return sintaxe() + "\nficheiro: caminho de um ficheiro de comandos, uma linha por comando; aspas para "
                       "caminhos com espacos."
                       "\nUsa o mesmo processamento do teclado."
                       "\nFalha: se nao abre ou excede 16 ficheiros encadeados."
                       "\nfim termina toda a sessao."
                       "\nExemplo: executa teste.txt.";
}

bool ComandoExecuta::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    std::ifstream entrada(ficheiro_);
    if (!entrada) {
        s << "Erro: nao foi possivel abrir o ficheiro de comandos: " << ficheiro_ << '\n';
        return true;
    }
    static int profundidade = 0;
    if (profundidade >= 16) {
        s << "Erro: limite de ficheiros de comandos encadeados atingido.\n";
        return true;
    }
    ++profundidade;
    const bool continuar = Analisador::executarFluxo(entrada, f, i, s, false);
    --profundidade;
    return continuar;
}

bool ComandoExecuta::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoExecuta::lerNome(std::istream &p, std::string &nome) {
    p >> std::ws;
    if (p.peek() == '"') {
        p.get();
        if (!std::getline(p, nome, '"') || p.eof())
            return false;
    } else if (!(p >> nome))
        return false;
    return nome.find_first_not_of(" \t\r\n") != std::string::npos;
}
bool ComandoExecuta::precisaFabrica() const { return false; }
