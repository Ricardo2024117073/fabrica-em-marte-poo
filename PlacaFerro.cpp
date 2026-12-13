#include "PlacaFerro.h"
#include "Settings.h"
PlacaFerro* PlacaFerro::clone() const { return new PlacaFerro(*this); }
char PlacaFerro::simbolo() const { return 'p'; }
std::string PlacaFerro::nome() const { return "placa de ferro"; }
int PlacaFerro::valor() const { return Settings::valor_placa_ferro; }
