#include "Item.h"
Item::~Item() = default;
Item *Item::refinar() const { return nullptr; }
char Item::simboloDeposito() const { return '\0'; }
std::string Item::nomeDeposito() const { return ""; }
