#include "Posicao.h"
#include <stdexcept>

Posicao::Posicao(int linha, int coluna) : linha_(linha), coluna_(coluna) {
    if (linha < 0 || linha >= 26 || coluna < 0 || coluna >= 26)
        throw std::out_of_range("Coordenadas fora do alfabeto a-z.");
}

int Posicao::linha() const { return linha_; }
int Posicao::coluna() const { return coluna_; }

std::string Posicao::texto() const {
    std::string resultado;
    resultado += static_cast<char>('a' + linha_);
    resultado += static_cast<char>('a' + coluna_);
    return resultado;
}

bool Posicao::formatoValido(const std::string& texto) {
    return texto.size() == 2 && texto[0] >= 'a' && texto[0] <= 'z' &&
           texto[1] >= 'a' && texto[1] <= 'z';
}

Posicao Posicao::deTexto(const std::string& texto) {
    if (!formatoValido(texto))
        throw std::invalid_argument("Usa duas letras minusculas, por exemplo ce.");
    return Posicao(texto[0] - 'a', texto[1] - 'a');
}
