#include "Refinaria.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>

char Refinaria::tipo() const { return 'r'; }

std::string Refinaria::nome() const { return "refinaria"; }

void Refinaria::atuar(Fabrica&, long long) {}

std::string Refinaria::configuracao() const { return ""; }

Refinaria::Refinaria(const Posicao& posicao, char direcao) : Maquina(posicao, direcao) {}

Maquina* Refinaria::clone() const { return new Refinaria(*this); }
