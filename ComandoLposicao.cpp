#include "ComandoLposicao.h"
#include <sstream>

bool ComandoLposicao::validar(std::istream &p) {
    return lerPosicao(p, posicao_) && inteiroOpcional(p, raio_, 0) && raio_ >= 0 && semMais(p);
}

std::string ComandoLposicao::sintaxe() const { return "lposicao <lc> [n]"; }

std::string ComandoLposicao::ajuda() const {
    return sintaxe() + "\nlc: duas letras minusculas."
                       "\nn: raio inteiro nao negativo, por omissao zero."
                       "\nConsulta terreno, deposito e maquina no quadrado recortado aos limites."
                       "\nFalha: sem fabrica ou se o centro esta fora dela."
                       "\nExemplo: lposicao df 2.";
}

bool ComandoLposicao::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    i.listarTerreno(f, posicao_, raio_, s);
    return true;
}

bool ComandoLposicao::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoLposicao::lerInteiro(std::istream &p, int &valor) {
    std::string texto;
    if (!(p >> texto))
        return false;
    std::istringstream numero(texto);
    char extra;
    return (numero >> valor) && !(numero >> extra);
}

bool ComandoLposicao::inteiroOpcional(std::istream &p, int &valor, int padrao) {
    p >> std::ws;
    if (p.eof()) {
        valor = padrao;
        return true;
    }
    return lerInteiro(p, valor);
}

bool ComandoLposicao::lerPosicao(std::istream &p, Posicao &posicao) {
    std::string texto;
    if (!(p >> texto) || !Posicao::formatoValido(texto))
        return false;
    posicao = Posicao::deTexto(texto);
    return true;
}
