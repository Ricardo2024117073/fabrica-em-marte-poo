#include "Terreno.h"
Terreno::~Terreno() = default;
bool Terreno::permiteMaquina() const { return true; }
int Terreno::quantidade() const { return 0; }
bool Terreno::deposito() const { return false; }
Item *Terreno::extrair() { return nullptr; }
bool Terreno::simboloMapaValido(char c) {
    return c == '.' || c == '#' || c == '%' || c == '$' || c == '~';
}
