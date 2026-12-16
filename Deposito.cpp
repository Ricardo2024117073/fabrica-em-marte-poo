#include "Deposito.h"
Deposito::Deposito(const Item &materia, int quantidade)
    : materia_(materia.clone()), quantidade_(quantidade > 0 ? quantidade : 0) {}
Deposito::Deposito(const Deposito &outro)
    : materia_(outro.materia_->clone()), quantidade_(outro.quantidade_) {}
Deposito &Deposito::operator=(const Deposito &outro) {
    if (this == &outro)
        return *this;
    Item *copia = outro.materia_->clone();
    delete materia_;
    materia_ = copia;
    quantidade_ = outro.quantidade_;
    return *this;
}
Deposito::~Deposito() { delete materia_; }
Terreno *Deposito::clone() const { return new Deposito(*this); }
char Deposito::simbolo() const { return materia_->simboloDeposito(); }
std::string Deposito::descricao() const { return materia_->nomeDeposito(); }
int Deposito::quantidade() const { return quantidade_; }
bool Deposito::deposito() const { return true; }
Item *Deposito::extrair() {
    if (quantidade_ == 0)
        return nullptr;
    Item *item = materia_->clone();
    --quantidade_;
    return item;
}
