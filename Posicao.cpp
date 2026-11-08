#include "Posicao.h"

Posicao::Posicao(int linha, int coluna) : linha_(linha), coluna_(coluna) {

}

bool Posicao::valida() const {
    return linha_ >= 0 && linha_ < 26 && coluna_ >= 0 && coluna_ < 26;
}

int Posicao::linha() const { return linha_; }
int Posicao::coluna() const { return coluna_; }

std::string Posicao::texto() const {
    if (!valida())
        return "";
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
        return Posicao(-1, -1);
    return Posicao(texto[0] - 'a', texto[1] - 'a');
}
