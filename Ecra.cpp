#include "Ecra.h"
#include <limits>
#include <ostream>

Ecra::Ecra(int linhas, int colunas)
    // para garantir que o ecra nunca seja criado com tamanhos invalidos
    : linhas_(linhas < 1                           ? 1
              : linhas > Settings::ecra_max_linhas ? Settings::ecra_max_linhas
                                                   : linhas),
      colunas_(colunas < 1                            ? 1
               : colunas > Settings::ecra_max_colunas ? Settings::ecra_max_colunas
                                                      : colunas) {
    limpar(); // limpa o buffer para preencher a matriz com espaços
}

// preenche todo o buffer com espaços e repõe o cursor na origem
void Ecra::limpar() {
    for (auto &linha : buffer_) // auto deduz o tipo; a referencia permite alterar cada linha.
        for (char &caracter : linha)
            caracter = ' ';
    posicionarCursor(0, 0);
}
// Define novas coordenadas do cursor no ecra
void Ecra::posicionarCursor(int linha, int coluna) {
    cursorLinha_ = linha;
    cursorColuna_ = coluna;
}
// escrever um caracter na posicao atual do cursor
void Ecra::escrever(char caracter) {
    if (caracter == '\n') { // se o carcter for uma quebra de linha
        if (cursorLinha_ < std::numeric_limits<long long>::max())
            ++cursorLinha_; // avança o cursor para a linha seguinte
        cursorColuna_ = 0;  // reinicia o cursor na primeira coluna da nova linha
        return;
    }
    if (cursorLinha_ >= 0 && cursorLinha_ < linhas_ && // se a linha atual esta da area visivel do ecra
        cursorColuna_ >= 0 && cursorColuna_ < colunas_)
        buffer_[cursorLinha_][cursorColuna_] = caracter; // grava o caracter na posicao do cursor
    // Recorte horizontal: nao passa automaticamente para a linha seguinte.
    if (cursorColuna_ < std::numeric_limits<long long>::max())
        ++cursorColuna_;
}

// escrever sequencialmente uma string de texto no ecra
void Ecra::escrever(const std::string &texto) {
    for (char caracter : texto)
        escrever(caracter);
}

// move o cursor para as coordenadas indicadas e escreve um caracteer
void Ecra::escrever(int linha, int coluna, char caracter) {
    posicionarCursor(linha, coluna);
    escrever(caracter);
}

// move o cursor para as coordenadas indicadas e escreve um texto
void Ecra::escrever(int linha, int coluna, const std::string &texto) {
    posicionarCursor(linha, coluna);
    escrever(texto);
}

void Ecra::moldura(int linha, int coluna, int altura, int largura) {
    if (altura <= 0 || largura <= 0)
        return;
    const long long baixo =
        static_cast<long long>(linha) + altura - 1; // calcula o indice da linha inferior da moldura
    const long long direita =
        static_cast<long long>(coluna) + largura - 1; // calcula o indice da coluna direita da moldura
    // Percorre apenas o ecra visivel, mesmo para molduras muito grandes.
    for (int l = 0; l < linhas_; ++l) {
        for (int c = 0; c < colunas_; ++c) {
            const bool horizontal =
                (l == linha ||
                 l == baixo) && // verifica se a celula atual pertence ao topo ou á base da moldura
                c >= coluna &&
                c <= direita; // e se esta dentro da largura especifica
            const bool vertical =
                (c == coluna ||
                 c == direita) && // verifica se a celula atual pertence á lateral esquerda ou direita
                l >= linha &&
                l <= baixo;             // e se esta dentro da altura especificada
            if (horizontal || vertical) // se pertencer a alguma das arestas ou cantos
                buffer_[l][c] = horizontal && vertical ? '+'
                                : horizontal
                                    ? '-'
                                    : '|'; // Desenha '+' nos cantos, '-' nas horizontais e '|' nas verticais
        }
    }
}

void Ecra::mostra(std::ostream &destino) const {
    char saida[Settings::ecra_max_linhas * (Settings::ecra_max_colunas + 1)];
    int tamanho = 0;
    for (int l = 0; l < linhas_; ++l) {
        for (int c = 0; c < colunas_; ++c)
            saida[tamanho++] = buffer_[l][c]; // copia o caracter da matriz para o buffer linear da saida
        saida[tamanho++] = '\n';              // adiciona uma quebra de linha ao fim de cada linha percorrida
    }
    destino.write(saida, tamanho);
}

int Ecra::linhas() const { return linhas_; }
int Ecra::colunas() const { return colunas_; }
