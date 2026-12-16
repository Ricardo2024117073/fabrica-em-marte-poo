#ifndef POO_ITEM_H
#define POO_ITEM_H
#include <string>
class Item {
  public:
    virtual ~Item();
    virtual Item *clone() const = 0;
    virtual char simbolo() const = 0;
    virtual std::string nome() const = 0;
    virtual int valor() const = 0;
    virtual Item *refinar() const;
    virtual char simboloDeposito() const;
    virtual std::string nomeDeposito() const;
};
#endif
