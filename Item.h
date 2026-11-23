#ifndef POO_ITEM_H
#define POO_ITEM_H
#include <string>
enum class TipoItem { Ferro, Silicio, Gelo, Placa, SilicioPuro, Agua, Kit };
class Item {
    TipoItem tipo_;
public:
    explicit Item(TipoItem tipo);
    TipoItem tipo() const;
    char simbolo() const;
    std::string nome() const;
    int valor() const;
};
#endif
