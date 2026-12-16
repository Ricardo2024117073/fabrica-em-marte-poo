#include "Reserva.h"

Reserva::Reserva(Item *item, long long instante) : item_(item), entrada_(instante) {}

Reserva::Reserva(const Reserva &outra)
    : item_(outra.item_ ? outra.item_->clone() : nullptr), entrada_(outra.entrada_) {}

Reserva &Reserva::operator=(const Reserva &outra) {
    if (this != &outra) {
        Item *copia = outra.item_ ? outra.item_->clone() : nullptr;
        delete item_;
        item_ = copia;
        entrada_ = outra.entrada_;
    }
    return *this;
}

Reserva::~Reserva() { delete item_; }

long long Reserva::entrada() const { return entrada_; }

std::string Reserva::nome() const { return item_ ? item_->nome() : "vazio"; }

Item *Reserva::retirar() {
    // A maquina passa a ser dona do item antes de a reserva ser removida.
    Item *resultado = item_;
    item_ = nullptr;
    return resultado;
}
