#ifndef POO_DEPOSITO_H
#define POO_DEPOSITO_H
#include "Item.h"
#include "Terreno.h"
class Deposito : public Terreno {
    Item *materia_;
    int quantidade_;

  public:
    Deposito(const Item &materia, int quantidade);
    Deposito(const Deposito &outro);
    Deposito &operator=(const Deposito &outro);
    ~Deposito() override;
    Terreno *clone() const override;
    char simbolo() const override;
    std::string descricao() const override;
    int quantidade() const override;
    bool deposito() const override;
    Item *extrair() override;
};
#endif
