#include "Agua.h"
#include "Settings.h"
Agua* Agua::clone() const { return new Agua(*this); }
char Agua::simbolo() const { return 'a'; }
std::string Agua::nome() const { return "agua"; }
int Agua::valor() const { return Settings::valor_agua; }
