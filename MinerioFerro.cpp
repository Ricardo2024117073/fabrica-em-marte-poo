#include "MinerioFerro.h"
#include "PlacaFerro.h"
#include "Settings.h"
MinerioFerro *MinerioFerro::clone() const { return new MinerioFerro(*this); }
char MinerioFerro::simbolo() const { return 'f'; }
std::string MinerioFerro::nome() const { return "minerio de ferro"; }
int MinerioFerro::valor() const { return Settings::valor_minerio_ferro; }
Item *MinerioFerro::refinar() const { return new PlacaFerro(); }
char MinerioFerro::simboloDeposito() const { return '%'; }
std::string MinerioFerro::nomeDeposito() const { return "deposito de ferro"; }
