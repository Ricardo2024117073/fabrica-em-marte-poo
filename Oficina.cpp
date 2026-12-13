#include "Oficina.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>

char Oficina::tipo() const { return 'o'; }

std::string Oficina::nome() const { return "oficina"; }

void Oficina::atuar(Fabrica&, long long) {}

std::string Oficina::configuracao() const { return "\nMelhorias: 0"; }

Oficina::Oficina(const Posicao& posicao, char direcao) : Maquina(posicao, direcao) {}

Maquina* Oficina::clone() const { return new Oficina(*this); }
