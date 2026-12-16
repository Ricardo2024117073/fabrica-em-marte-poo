#include "ComandoVende.h"

bool ComandoVende::validar(std::istream &p) { return lerPosicao(p, posicao_) && semMais(p); }

std::string ComandoVende::sintaxe() const { return "vende <lc>"; }

std::string ComandoVende::ajuda() const {
    return sintaxe() +
           "\nlc: duas letras da posicao."
           "\nVende a maquina e elimina os seus itens; devolve a percentagem do custo indicada em Settings."
           "\nFalha: sem fabrica ou sem maquina na posicao."
           "\nExemplo: vende ab.";
}

bool ComandoVende::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    std::string erro;
    if (f.vender(posicao_, erro))
        i.mostrarFabrica(f, s);
    else
        s << "Erro: " << erro << '\n';
    return true;
}

bool ComandoVende::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoVende::lerPosicao(std::istream &p, Posicao &posicao) {
    std::string texto;
    if (!(p >> texto) || !Posicao::formatoValido(texto))
        return false;
    posicao = Posicao::deTexto(texto);
    return true;
}
