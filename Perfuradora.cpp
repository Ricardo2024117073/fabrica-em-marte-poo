#include "Perfuradora.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>

char Perfuradora::tipo() const { return 'p'; }

std::string Perfuradora::nome() const { return "perfuradora"; }

std::string Perfuradora::configuracao() const {
    return "progresso: " + std::to_string(progresso_) + "/" +
           std::to_string(duracao(Settings::perfuradora_periodo)) + ", perda: " + std::to_string(perda()) +
           "%, Melhorias: " + std::to_string(getMelhorias());
}

void Perfuradora::atuar(Fabrica &f, long long instante) {
    if (cheia(Settings::perfuradora_capacidade)) {
        despachar(f, instante);
        return;
    }
    if (getItem())
        despachar(f, instante);
    if (Settings::perfuradora_capacidade < 1)
        return;
    const Terreno *terreno = f.terreno(posicao());
    if (!terreno || !terreno->deposito()) {
        progresso_ = 0;
        return;
    }
    ++progresso_;
    if (progresso_ < duracao(Settings::perfuradora_periodo))
        return;
    progresso_ = 0;
    Item *extraido = f.extrair(posicao());
    if (!extraido)
        return;
    if (std::rand() % 100 < perda()) {
        delete extraido;
        f.registarPerda();
    } else {
        guardar(extraido, instante);
    }
}

Perfuradora::Perfuradora(const Posicao &posicao, char direcao) : MaquinaComFila(posicao, direcao) {}

Maquina *Perfuradora::clone() const { return new Perfuradora(*this); }

#include <algorithm>
int Perfuradora::perda() const {
    return std::max(0, Settings::perfuradora_prob_perda -
                           getMelhorias() * Settings::perfuradora_melhoria_reducao_prob);
}
int Perfuradora::custoMelhoria() const {
    return perda() > 0 && Settings::perfuradora_melhoria_reducao_prob > 0
               ? Settings::perfuradora_melhoria_custo
               : -1;
}
