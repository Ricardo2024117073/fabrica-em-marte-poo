#ifndef POO_2627_ECRA_H
#define POO_2627_ECRA_H

#include <iostream>
#include <string>
#include "Settings.h"

// Utilitario independente do simulador. Coordenadas internas comecam em zero.
class Ecra {
public:
    explicit Ecra(int linhas = Settings::ecra_max_linhas,
                  int colunas = Settings::ecra_max_colunas);
    void limpar();
    void posicionarCursor(int linha, int coluna);
    void escrever(char caracter);
    void escrever(const std::string& texto);
    void escrever(int linha, int coluna, char caracter);
    void escrever(int linha, int coluna, const std::string& texto);
    void moldura(int linha, int coluna, int altura, int largura);
    void mostra(std::ostream& destino) const;
    int linhas() const;
    int colunas() const;

private:
    char buffer_[Settings::ecra_max_linhas][Settings::ecra_max_colunas];
    int linhas_;
    int colunas_;
    long long cursorLinha_ = 0;
    long long cursorColuna_ = 0;
};

#endif
