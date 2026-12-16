#ifndef POO_2627_ECRA_H
#define POO_2627_ECRA_H

#include "Settings.h"
#include <iostream>
#include <string>

// Utilitario independente do simulador. Coordenadas internas comecam em zero.
class Ecra {
  public:
    // construtor que define as dimensoes do ecra
    explicit Ecra(int linhas = Settings::ecra_max_linhas, // explicit evita conversoes implicitas indesejadas
                                                          // por parte do compilador
                  int colunas = Settings::ecra_max_colunas);
    void limpar(); // declara o metodo para limpar o buffer do ecra com espaços em branco
    void posicionarCursor(int linha, int coluna); // Altera o cursor virtual.
    void escrever(char caracter);                 // Escreve na posicao do cursor.
    void
    escrever(const std::string &texto); // declara o metodo para escrever uma string texto na posicao atual
    void escrever(int linha, int coluna, char caracter);            // mover o cursor e escrever o caracter
    void escrever(int linha, int coluna, const std::string &texto); // mover cursor e escrever texto completo
    void moldura(int linha, int coluna, int altura, int largura);   // metodo para desenhar a caixa
    void mostra(std::ostream &destino) const; // metodo para imprimir o buffer no fluxo de saida especificado
    int linhas() const;                       // metodo de consulta para obter o numero de linhas
    int colunas() const;                      // metodo de consulta para obter o numero de colunas

  private:
    char buffer_[Settings::ecra_max_linhas]
                [Settings::ecra_max_colunas]; // matriz estatica de caracteres que armazena a imagem do ecra
    int linhas_;
    int colunas_;
    long long cursorLinha_ = 0;
    long long cursorColuna_ = 0;
};

#endif
