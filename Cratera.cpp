#include "Cratera.h"
Terreno *Cratera::clone() const { return new Cratera(*this); }
char Cratera::simbolo() const { return '#'; }
std::string Cratera::descricao() const { return "cratera"; }
bool Cratera::permiteMaquina() const { return false; }
