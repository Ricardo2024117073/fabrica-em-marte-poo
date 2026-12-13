#include "Agua.h"
#include "Gelo.h"
#include "Settings.h"
Gelo* Gelo::clone() const { return new Gelo(*this); }
char Gelo::simbolo() const { return 'g'; }
std::string Gelo::nome() const { return "gelo"; }
int Gelo::valor() const { return Settings::valor_gelo; }
Item* Gelo::refinar() const { return new Agua(); }
char Gelo::simboloDeposito() const { return '~'; }
std::string Gelo::nomeDeposito() const { return "deposito de gelo"; }
