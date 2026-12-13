#ifndef POO_2627_FABRICA_H
#define POO_2627_FABRICA_H

#include <iostream>
#include <string>
#include "Posicao.h"
#include "Terreno.h"
#include "Maquina.h"

class Fabrica {
public:
    Fabrica();
    Fabrica(const Fabrica& outra);
    Fabrica& operator=(const Fabrica& outra);
    ~Fabrica();

    bool criarAleatoria(int linhas, int colunas, std::string& erro);
    bool carregar(std::istream& origem, std::string& erro);
    bool carregarFicheiro(const std::string& nome, std::string& erro);
    bool criada() const;
    int linhas() const;
    int colunas() const;
    int creditos() const;
    bool contem(const Posicao& posicao) const;
    const Terreno* terreno(const Posicao& posicao) const;

    long long instante() const;
    int numeroMaquinas() const;
    const Maquina* maquina(const Posicao& posicao) const;
    bool comprar(char tipo, const Posicao& posicao, char direcao, std::string& erro);
    bool vender(const Posicao& posicao, std::string& erro);
    bool rodar(const Posicao& posicao, char direcao, std::string& erro);
    bool avancar(std::string& erro);
    bool entregar(const Maquina& origem, Item* item);
    Item* extrair(const Posicao& posicao);
    void registarPerda();
    void registarBloqueio();
    std::string resumo() const;
    void estado(std::ostream& saida) const;

    // Aloca dinamicamente um array de Posicao e devolve o numero de elementos em 'total'
    // Quem chama e responsavel por fazer delete[] ao ponteiro devolvido
    Posicao* posicoesNaArea(const Posicao& centro, int raio, int& total) const;

private:
    int linhas_ = 0;
    int colunas_ = 0;
    int creditos_;
    Terreno** terrenos_ = nullptr;
    Maquina** maquinas_ = nullptr;
    long long instante_ = 0;
    int numeroMaquinas_ = 0;
    int extraidos_ = 0, entregues_ = 0, perdidos_ = 0, bloqueios_ = 0;
    std::string esgotados_;
    Maquina* procurar(const Posicao& posicao) const;

    static bool dimensoesValidas(int linhas, int colunas, std::string& erro);
    static bool quantidadesValidas(std::string& erro);
    Terreno* criarTerreno(char simbolo);
    static void libertarTerrenos(Terreno** terrenos, int total);
    void assumirTerrenos(int linhas, int colunas, Terreno** novosTerrenos);
};

#endif