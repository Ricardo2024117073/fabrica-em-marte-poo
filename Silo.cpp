#include "Silo.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>
Silo::~Silo() { while (primeiro_) retirarPrimeiro(true); }
char Silo::tipo() const { return 's'; }
std::string Silo::nome() const { return "silo"; }
bool Silo::receber(Item* item, long long instante) {
    if (!item) return false;
    No* novo = new No{item, instante, nullptr};
    if (ultimo_) ultimo_->seguinte=novo;
    else primeiro_=novo;
    ultimo_=novo;
    return true;
}
void Silo::retirarPrimeiro(bool destruirItem) {
    No* antigo=primeiro_;
    primeiro_=antigo->seguinte;
    if (!primeiro_) ultimo_=nullptr;
    if (destruirItem) delete antigo->item;
    delete antigo;
}
void Silo::atuar(Fabrica& f, long long instante) {
    // Itens recebidos neste instante so podem atuar no seguinte.
    if (!primeiro_ || primeiro_->entrada >= instante) return;
    if (std::rand()%100 < Settings::silo_prob_perda) {
        retirarPrimeiro(true);
        f.registarPerda();
    }
    if (!primeiro_ || primeiro_->entrada >= instante) return;
    if (f.entregar(*this, primeiro_->item)) retirarPrimeiro(false);
    else f.registarBloqueio();
}
std::string Silo::conteudo() const {
    if (!primeiro_) return "vazio";
    std::string resultado;
    for (No* no=primeiro_; no; no=no->seguinte) {
        if (!resultado.empty()) resultado+=", ";
        resultado+=no->item->nome();
    }
    return resultado;
}
std::string Silo::configuracao() const {
    return "primeiro a entrar, primeiro a sair, sem limite de capacidade, Perda: "+std::to_string(Settings::silo_prob_perda)+"%\nMelhorias: 0";
}

Silo::Silo(const Posicao& posicao, char direcao) : Maquina(posicao, direcao) {}
Silo::Silo(const Silo& outro) : Maquina(outro) {
    try {
        for (No* no = outro.primeiro_; no; no = no->seguinte) {
            No* novo = new No{nullptr, no->entrada, nullptr};
            if (ultimo_) ultimo_->seguinte = novo;
            else primeiro_ = novo;
            ultimo_ = novo;
            novo->item = new Item(*no->item);
        }
    } catch (...) {
        while (primeiro_) retirarPrimeiro(true);
        throw;
    }
}
Silo& Silo::operator=(const Silo& outro) {
    if (this == &outro) return *this;
    Silo copia(outro);
    Maquina::operator=(outro);
    No* anterior = primeiro_;
    primeiro_ = copia.primeiro_;
    copia.primeiro_ = anterior;
    anterior = ultimo_;
    ultimo_ = copia.ultimo_;
    copia.ultimo_ = anterior;
    return *this;
}
Maquina* Silo::clone() const { return new Silo(*this); }
