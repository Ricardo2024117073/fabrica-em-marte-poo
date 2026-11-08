#ifndef POO_2627_FABRICA_H
#define POO_2627_FABRICA_H

#include <iostream>
#include <random>
#include <string>
#include <vector>
#include "Posicao.h"
#include "Terreno.h"

class Fabrica {
public:
    Fabrica();
    explicit Fabrica(unsigned int semente);
    bool criarAleatoria(int linhas, int colunas, std::string& erro);
    bool carregar(std::istream& origem, std::string& erro);
    bool carregarFicheiro(const std::string& nome, std::string& erro);
    bool criada() const;
    int linhas() const;
    int colunas() const;
    int creditos() const;
    bool contem(const Posicao& posicao) const;
    bool terreno(const Posicao& posicao, Terreno& resultado) const;
    std::vector<Posicao> posicoesNaArea(const Posicao& centro, int raio) const;

private:
    int linhas_ = 0;
    int colunas_ = 0;
    int creditos_;
    std::vector<Terreno> terrenos_;
    std::mt19937 gerador_;

    static bool dimensoesValidas(int linhas, int colunas, std::string& erro);
    static bool quantidadesValidas(std::string& erro);
    Terreno criarTerreno(TipoTerreno tipo);
    void assumirTerrenos(int linhas, int colunas, std::vector<Terreno>& terrenos);
};

#endif
