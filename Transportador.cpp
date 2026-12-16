#include "Transportador.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>

char Transportador::tipo() const { return 't'; }

std::string Transportador::nome() const { return "transportador"; }

char Transportador::simbolo() const {
    if (getItem())
        return getItem()->simbolo();
    switch (direcao()) {
    case 'c':
        return '^';
    case 'b':
        return 'v';
    case 'e':
        return '<';
    default:
        return '>';
    }
}

bool Transportador::receber(Item *item, long long instante) {
    if (!item || cheia(Settings::transportador_capacidade))
        return false;
    guardar(item, instante);
    return true;
}

void Transportador::atuar(Fabrica &f, long long instante) { despachar(f, instante); }

Transportador::Transportador(const Posicao &posicao, char direcao) : MaquinaComFila(posicao, direcao) {}

Maquina *Transportador::clone() const { return new Transportador(*this); }
