#include "ComandoMelhora.h"

bool ComandoMelhora::validar(std::istream &p) { return lerPosicao(p, posicao_) && semMais(p); }

std::string ComandoMelhora::sintaxe() const { return "melhora <lc>"; }

std::string ComandoMelhora::ajuda() const {
    return sintaxe() + "\nlc: duas letras da posicao."
                       "\nmelhora uma maquina, pagando o custo de Settings; nao altera maquinas sem melhoria."
                       "\nPode falhar sem fabrica, maquina ou creditos."
                       "\nExemplo: melhora ab.";
}

bool ComandoMelhora::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    std::string erro;
    if (!f.melhora(posicao_, erro))
        s << "Erro: " << erro << '\n';
    else
        i.mostrarFabrica(f, s);
    return true;
}

bool ComandoMelhora::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoMelhora::lerPosicao(std::istream &p, Posicao &posicao) {
    std::string texto;
    if (!(p >> texto) || !Posicao::formatoValido(texto))
        return false;
    posicao = Posicao::deTexto(texto);
    return true;
}
