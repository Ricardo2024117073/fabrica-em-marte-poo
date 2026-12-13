#include "SilicioPuro.h"
#include "Settings.h"
SilicioPuro* SilicioPuro::clone() const { return new SilicioPuro(*this); }
char SilicioPuro::simbolo() const { return 'i'; }
std::string SilicioPuro::nome() const { return "silicio puro"; }
int SilicioPuro::valor() const { return Settings::valor_silicio_puro; }
