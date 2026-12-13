#include "Transportador.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>

char Transportador::tipo() const { return 't'; }

std::string Transportador::nome() const { return "transportador"; }

char Transportador::simbolo() const {
    if (item_) return item_->simbolo();
    switch(direcao()) { case 'c': return '^'; case 'b': return 'v'; case 'e': return '<'; default: return '>'; }
}

bool Transportador::receber(Item* item, long long instante) {
    if (!item || item_ || Settings::transportador_capacidade < 1) return false;
    item_=item; entrada_=instante; return true;
}

void Transportador::atuar(Fabrica& f, long long instante) { entregar(f, instante); }

Transportador::Transportador(const Posicao& posicao, char direcao) : Maquina(posicao, direcao) {}

Maquina* Transportador::clone() const { return new Transportador(*this); }
