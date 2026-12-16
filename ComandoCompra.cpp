#include "ComandoCompra.h"

bool ComandoCompra::validar(std::istream &p) {
    return lerTipo(p, tipo_) && lerPosicao(p, posicao_) && lerDirecao(p, direcao_) && semMais(p);
}

std::string ComandoCompra::sintaxe() const { return "compra <tipo> <lc> <dir>"; }

std::string ComandoCompra::ajuda() const {
    return sintaxe() +
           "\ntipo: p perfuradora, t transportador, r refinaria, o oficina, s silo, l lancador."
           "\nlc: duas letras da posicao."
           "\ndir: c, b, e ou d."
           "\nCompra - Falha: sem fabrica, sem creditos, fora da area, numa cratera ou numa posicao ocupada."
           "\nExemplo: compra s ab d.";
}

bool ComandoCompra::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    std::string erro;
    if (f.comprar(tipo_, posicao_, direcao_, erro))
        i.mostrarFabrica(f, s);
    else
        s << "Erro: " << erro << '\n';
    return true;
}

bool ComandoCompra::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoCompra::lerPosicao(std::istream &p, Posicao &posicao) {
    std::string texto;
    if (!(p >> texto) || !Posicao::formatoValido(texto))
        return false;
    posicao = Posicao::deTexto(texto);
    return true;
}

bool ComandoCompra::lerDirecao(std::istream &p, char &direcao) {
    std::string texto;
    if (!(p >> texto) || texto.size() != 1 || !Maquina::direcaoValida(texto[0]))
        return false;
    direcao = texto[0];
    return true;
}

bool ComandoCompra::lerTipo(std::istream &p, char &tipo) {
    std::string texto;
    if (!(p >> texto) || texto.size() != 1 || !Maquina::tipoValido(texto[0]))
        return false;
    tipo = texto[0];
    return true;
}
