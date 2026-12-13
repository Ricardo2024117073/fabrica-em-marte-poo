#include "Lancador.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>

char Lancador::tipo() const { return 'l'; }

std::string Lancador::nome() const { return "lancador"; }

void Lancador::atuar(Fabrica&, long long) {}

std::string Lancador::configuracao() const { return "\nMelhorias: 0"; }

Lancador::Lancador(const Posicao& posicao, char direcao) : Maquina(posicao, direcao) {}

Maquina* Lancador::clone() const { return new Lancador(*this); }
