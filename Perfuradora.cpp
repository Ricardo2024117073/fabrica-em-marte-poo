#include "Perfuradora.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>

char Perfuradora::tipo() const { return 'p'; }

std::string Perfuradora::nome() const { return "perfuradora"; }

std::string Perfuradora::configuracao() const {
    return "progresso: "+std::to_string(progresso_)+"/"+std::to_string(Settings::perfuradora_periodo)+
        ", perda: "+std::to_string(Settings::perfuradora_prob_perda)+"%, Melhorias: 0";
}

void Perfuradora::atuar(Fabrica& f, long long instante) {
    if (item_) { entregar(f, instante); return; }
    if (Settings::perfuradora_capacidade < 1) return;
    const Terreno* terreno = f.terreno(posicao());
    if (!terreno || !terreno->deposito()) { progresso_=0; return; }
    ++progresso_;
    if (progresso_ < Settings::perfuradora_periodo) return;
    progresso_=0;
    Item* extraido=f.extrair(posicao());
    if (!extraido) return;
    if (std::rand()%100 < Settings::perfuradora_prob_perda) {
        delete extraido;
        f.registarPerda();
    } else { item_=extraido; entrada_=instante; }
}

Perfuradora::Perfuradora(const Posicao& posicao, char direcao) : Maquina(posicao, direcao) {}

Maquina* Perfuradora::clone() const { return new Perfuradora(*this); }
