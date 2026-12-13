#include "SilicioPuro.h"
#include "SilicioBruto.h"
#include "Settings.h"
SilicioBruto* SilicioBruto::clone() const { return new SilicioBruto(*this); }
char SilicioBruto::simbolo() const { return 's'; }
std::string SilicioBruto::nome() const { return "silicio bruto"; }
int SilicioBruto::valor() const { return Settings::valor_silicio_bruto; }
Item* SilicioBruto::refinar() const { return new SilicioPuro(); }
char SilicioBruto::simboloDeposito() const { return '$'; }
std::string SilicioBruto::nomeDeposito() const { return "deposito de silicio"; }
