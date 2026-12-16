#include "Lancador.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>

char Lancador::tipo() const { return 'l'; }

std::string Lancador::nome() const { return "lancador"; }

bool Lancador::receber(Item *item, long long t) {
    if (!item || getItem())
        return false;
    substituirItem(item, t);
    return true;
}
void Lancador::atuar(Fabrica &f, long long t) {
    const int limite = duracao(Settings::lancador_recarga);
    if (carga_ < limite)
        ++carga_;
    if (!getItem() || getEntrada() >= t || carga_ < limite)
        return;
    if (std::rand() % 100 < perda())
        f.registarPerda();
    else
        f.enviar(*getItem());
    substituirItem(nullptr, -1);
    carga_ = 0;
}
std::string Lancador::configuracao() const {
    return "carga: " + std::to_string(carga_) + "/" + std::to_string(duracao(Settings::lancador_recarga)) +
           ", perda: " + std::to_string(perda()) + "%, melhorias: " + std::to_string(getMelhorias());
}

Lancador::Lancador(const Posicao &posicao, char direcao) : Maquina(posicao, direcao) {}

Maquina *Lancador::clone() const { return new Lancador(*this); }

#include <algorithm>
int Lancador::perda() const {
    return std::max(0, Settings::lancador_prob_perda - getMelhorias() * Settings::lancador_melhoria_reducao_prob);
}
int Lancador::custoMelhoria() const {
    return perda() > 0 && Settings::lancador_melhoria_reducao_prob > 0 ? Settings::lancador_melhoria_custo
                                                                       : -1;
}
