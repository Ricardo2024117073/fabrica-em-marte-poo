#include "Silo.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>
#include <limits>
Silo::Silo(const Posicao &posicao, char direcao) : Maquina(posicao, direcao) {}
Silo::~Silo() { limpar(); }
void Silo::limpar() {
    for (int i = 0; i < total_; ++i)
        delete itens_[i];
    delete[] itens_;
    delete[] entradas_;
    itens_ = nullptr;
    entradas_ = nullptr;
    total_ = 0;
}

//copia profunda do silo
Silo::Silo(const Silo &outro) : Maquina(outro) {
    if (!outro.total_)
        return;
    try {
        itens_ = new Item *[outro.total_] {};
        entradas_ = new long long[outro.total_];
        total_ = outro.total_;
        for (int i = 0; i < total_; ++i) {
            itens_[i] = outro.itens_[i]->clone();
            entradas_[i] = outro.entradas_[i];
        }
    } catch (...) {
        limpar();
        throw;
    }
}
Silo &Silo::operator=(const Silo &outro) {
    if (this == &outro)
        return *this;
    Silo copia(outro);
    Maquina::operator=(outro);
    Item **anteriores = itens_;
    itens_ = copia.itens_;
    copia.itens_ = anteriores;
    long long *entradas = entradas_;
    entradas_ = copia.entradas_;
    copia.entradas_ = entradas;
    int total = total_;
    total_ = copia.total_;
    copia.total_ = total;
    return *this;
}
Maquina *Silo::clone() const { return new Silo(*this); }
char Silo::tipo() const { return 's'; }
std::string Silo::nome() const { return "silo"; }
bool Silo::receber(Item *item, long long instante) {
    if (!item || total_ == std::numeric_limits<int>::max())
        return false;
    Item **novos = new Item *[total_ + 1];
    long long *entradas = nullptr;
    try {
        entradas = new long long[total_ + 1];
    } catch (...) {
        delete[] novos;
        throw;
    }
    for (int i = 0; i < total_; ++i) {
        novos[i] = itens_[i];
        entradas[i] = entradas_[i];
    }
    novos[total_] = item;
    entradas[total_] = instante;
    delete[] itens_;
    delete[] entradas_;
    itens_ = novos;
    entradas_ = entradas;
    ++total_;
    return true;
}
void Silo::prepararRetirada(Item **&itens, long long *&entradas) const {
    itens = nullptr;
    entradas = nullptr;
    if (total_ <= 1)
        return;
    itens = new Item *[total_ - 1];
    try {
        entradas = new long long[total_ - 1];
    } catch (...) {
        delete[] itens;
        throw;
    }
    for (int i = 1; i < total_; ++i) {
        itens[i - 1] = itens_[i];
        entradas[i - 1] = entradas_[i];
    }
}
void Silo::concluirRetirada(Item **itens, long long *entradas, bool destruirItem) {
    if (destruirItem)
        delete itens_[0];
    delete[] itens_;
    delete[] entradas_;
    itens_ = itens;
    entradas_ = entradas;
    --total_;
}
void Silo::atuar(Fabrica &f, long long instante) {
    if (!total_ || entradas_[0] >= instante)
        return;
    if (std::rand() % 100 < perda()) {
        Item **itens;
        long long *entradas;
        prepararRetirada(itens, entradas);
        concluirRetirada(itens, entradas, true);
        f.registarPerda();
    }
    if (!total_ || entradas_[0] >= instante)
        return;
    Item **itens;
    long long *entradas;
    prepararRetirada(itens, entradas);
    bool entregue = false;
    try {
        entregue = f.entregar(*this, itens_[0]);
    } catch (...) {
        delete[] itens;
        delete[] entradas;
        throw;
    }
    if (entregue)
        concluirRetirada(itens, entradas, false);
    else {
        delete[] itens;
        delete[] entradas;
        f.registarBloqueio();
    }
}
std::string Silo::conteudo() const {
    if (!total_)
        return "vazio";
    std::string resultado;
    for (int i = 0; i < total_; ++i) {
        if (i)
            resultado += ", ";
        resultado += itens_[i]->nome();
    }
    return resultado;
}
std::string Silo::configuracao() const {
    return "primeiro a entrar, primeiro a sair, sem limite de capacidade, Perda: " + std::to_string(perda()) +
           "%\nMelhorias: " + std::to_string(getMelhorias());
}

#include <algorithm>
int Silo::perda() const {
    return std::max(0, Settings::silo_prob_perda - getMelhorias() * Settings::silo_melhoria_reducao_prob);
}
int Silo::custoMelhoria() const {
    return perda() > 0 && Settings::silo_melhoria_reducao_prob > 0 ? Settings::silo_melhoria_custo : -1;
}
