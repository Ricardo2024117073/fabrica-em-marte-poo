#include "ComandoRoda.h"

bool ComandoRoda::validar(std::istream &p) {
    return lerPosicao(p, posicao_) && lerDirecao(p, direcao_) && semMais(p);
}

std::string ComandoRoda::sintaxe() const { return "roda <lc> <dir>"; }

std::string ComandoRoda::ajuda() const {
    return sintaxe() + "\nlc: duas letras da posicao."
                       "\ndir: c cima, b baixo, e esquerda, d direita."
                       "\nAltera a saida."
                       "\nFalha: sem fabrica, sem maquina ou com direcao invalida."
                       "\nExemplo: roda ab b.";
}

bool ComandoRoda::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    std::string erro;
    if (f.rodar(posicao_, direcao_, erro))
        i.mostrarFabrica(f, s);
    else
        s << "Erro: " << erro << '\n';
    return true;
}

bool ComandoRoda::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoRoda::lerPosicao(std::istream &p, Posicao &posicao) {
    std::string texto;
    if (!(p >> texto) || !Posicao::formatoValido(texto))
        return false;
    posicao = Posicao::deTexto(texto);
    return true;
}

bool ComandoRoda::lerDirecao(std::istream &p, char &direcao) {
    std::string texto;
    if (!(p >> texto) || texto.size() != 1 || !Maquina::direcaoValida(texto[0]))
        return false;
    direcao = texto[0];
    return true;
}
