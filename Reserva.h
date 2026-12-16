#ifndef POO_RESERVA_H
#define POO_RESERVA_H
#include "Item.h"

// Unidade em espera numa perfuradora ou num transportador com capacidade extra.
class Reserva {
    Item *item_;
    long long entrada_;

  public:
    Reserva(Item *item, long long instante);
    Reserva(const Reserva &outra);
    Reserva &operator=(const Reserva &outra);
    ~Reserva();
    long long entrada() const;
    std::string nome() const;
    Item *retirar();
};
#endif
