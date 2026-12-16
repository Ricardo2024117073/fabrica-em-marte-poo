#ifndef POO_2627_FABRICA_H
#define POO_2627_FABRICA_H

#include "Maquina.h"
#include "Posicao.h"
#include "Terreno.h"
#include <iostream>
#include <map>
#include <string>

class Fabrica {
  public:
    int numeroEngenheiros() const { return static_cast<int>(engenheiros_.size()); }
    bool contrata(const std::string &, std::string &);
    bool atribui(int, const Posicao &, std::string &);
    bool despede(int, std::string &);
    bool melhora(const Posicao &, std::string &);
    bool grava(const std::string &, std::string &);
    bool recupera(const std::string &, std::string &);
    void enviar(const Item &);
    void registarProducao() { ++producoes_; }
    Fabrica();
    Fabrica(const Fabrica &outra);
    Fabrica &operator=(const Fabrica &outra);
    ~Fabrica();

    bool criarAleatoria(int linhas, int colunas, std::string &erro);
    bool carregar(std::istream &origem, std::string &erro);
    bool carregarFicheiro(const std::string &nome, std::string &erro);
    bool criada() const;
    int linhas() const;
    int colunas() const;
    int creditos() const;
    bool contem(const Posicao &posicao) const;
    const Terreno *terreno(const Posicao &posicao) const;

    long long instante() const;
    int numeroMaquinas() const;
    const Maquina *maquina(const Posicao &posicao) const;
    bool comprar(char tipo, const Posicao &posicao, char direcao, std::string &erro);
    bool vender(const Posicao &posicao, std::string &erro);
    bool rodar(const Posicao &posicao, char direcao, std::string &erro);
    bool avancar(std::string &erro);
    bool entregar(const Maquina &origem, Item *item);
    Item *extrair(const Posicao &posicao);
    void registarPerda();
    void registarBloqueio();
    std::string resumo() const;
    void estado(std::ostream &saida) const;

    // Aloca dinamicamente um array de Posicao e devolve o numero de elementos em 'total'
    // Quem chama e responsavel por fazer delete[] ao ponteiro devolvido
    Posicao *posicoesNaArea(const Posicao &centro, int raio, int &total) const;

  private:
    // O arquivo pertence a sessao e nao entra nas copias.
    std::map<std::string, Fabrica> arquivo_;
    std::map<int, std::string> engenheiros_;
    int proximo_ = 1;
    std::map<char, long long> enviados_;
    int producoes_ = 0, ganhos_ = 0, salarios_ = 0;
    std::string remessa_;
    void verificarSaldo();
    Maquina *posto(int id) const;
    int linhas_ = 0;
    int colunas_ = 0;
    int creditos_;
    Terreno **terrenos_ = nullptr;
    Maquina **maquinas_ = nullptr;
    long long instante_ = 0;
    int numeroMaquinas_ = 0;
    int extraidos_ = 0, entregues_ = 0, perdidos_ = 0, bloqueios_ = 0;
    std::string esgotados_;
    Maquina *procurar(const Posicao &posicao) const;

    static bool dimensoesValidas(int linhas, int colunas, std::string &erro);
    static bool quantidadesValidas(std::string &erro);
    Terreno *criarTerreno(char simbolo);
    static void libertarTerrenos(Terreno **terrenos, int total);
    void assumirTerrenos(int linhas, int colunas, Terreno **novosTerrenos);
};

#endif