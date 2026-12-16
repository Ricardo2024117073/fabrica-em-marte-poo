#include "Solo.h"
Terreno *Solo::clone() const { return new Solo(*this); }
char Solo::simbolo() const { return ' '; }
std::string Solo::descricao() const { return "solo"; }
