#include "KitHabitat.h"
#include "Settings.h"
KitHabitat *KitHabitat::clone() const { return new KitHabitat(*this); }
char KitHabitat::simbolo() const { return 'k'; }
std::string KitHabitat::nome() const { return "kit de habitat"; }
int KitHabitat::valor() const { return Settings::valor_kit_habitat; }
