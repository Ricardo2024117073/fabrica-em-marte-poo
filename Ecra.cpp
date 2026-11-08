#include "Ecra.h"
#include <limits>
#include <ostream>

Ecra::Ecra(int linhas, int colunas)
    : linhas_(linhas < 1 ? 1 : linhas > Settings::ecra_max_linhas ? Settings::ecra_max_linhas : linhas),
      colunas_(colunas < 1 ? 1 : colunas > Settings::ecra_max_colunas ? Settings::ecra_max_colunas : colunas) {
    limpar();
}

void Ecra::limpar() {
    for (auto& linha : buffer_)
        for (char& caracter : linha)
            caracter = ' ';
    posicionarCursor(0, 0);
}

void Ecra::posicionarCursor(int linha, int coluna) {
    cursorLinha_ = linha;
    cursorColuna_ = coluna;
}

void Ecra::escrever(char caracter) {
    if (caracter == '\n') {
        if (cursorLinha_ < std::numeric_limits<long long>::max())
            ++cursorLinha_;
        cursorColuna_ = 0;
        return;
    }
    if (cursorLinha_ >= 0 && cursorLinha_ < linhas_ &&
        cursorColuna_ >= 0 && cursorColuna_ < colunas_)
        buffer_[cursorLinha_][cursorColuna_] = caracter;
    // Recorte horizontal: nao passa automaticamente para a linha seguinte.
    if (cursorColuna_ < std::numeric_limits<long long>::max())
        ++cursorColuna_;
}

void Ecra::escrever(const std::string& texto) {
    for (char caracter : texto)
        escrever(caracter);
}

void Ecra::escrever(int linha, int coluna, char caracter) {
    posicionarCursor(linha, coluna);
    escrever(caracter);
}

void Ecra::escrever(int linha, int coluna, const std::string& texto) {
    posicionarCursor(linha, coluna);
    escrever(texto);
}

void Ecra::moldura(int linha, int coluna, int altura, int largura) {
    if (altura <= 0 || largura <= 0)
        return;
    const long long baixo = static_cast<long long>(linha) + altura - 1;
    const long long direita = static_cast<long long>(coluna) + largura - 1;
    // Percorre apenas o ecra visivel, mesmo para molduras muito grandes.
    for (int l = 0; l < linhas_; ++l) {
        for (int c = 0; c < colunas_; ++c) {
            const bool horizontal = (l == linha || l == baixo) &&
                                    c >= coluna && c <= direita;
            const bool vertical = (c == coluna || c == direita) &&
                                  l >= linha && l <= baixo;
            if (horizontal || vertical)
                buffer_[l][c] = horizontal && vertical ? '+' : horizontal ? '-' : '|';
        }
    }
}

void Ecra::mostra(std::ostream& destino) const {
    char saida[Settings::ecra_max_linhas * (Settings::ecra_max_colunas + 1)];
    int tamanho = 0;
    for (int l = 0; l < linhas_; ++l) {
        for (int c = 0; c < colunas_; ++c)
            saida[tamanho++] = buffer_[l][c];
        saida[tamanho++] = '\n';
    }
    destino.write(saida, tamanho);
}

int Ecra::linhas() const { return linhas_; }
int Ecra::colunas() const { return colunas_; }
