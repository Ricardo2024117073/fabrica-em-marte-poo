#include "Item.h"
#include "Settings.h"
Item::Item(TipoItem tipo) : tipo_(tipo) {}
TipoItem Item::tipo() const { return tipo_; }
char Item::simbolo() const {
    const char simbolos[] = {'f','s','g','p','i','a','k'};
    return simbolos[static_cast<int>(tipo_)];
}
std::string Item::nome() const {
    const char* nomes[] = {"minerio de ferro", "silicio bruto", "gelo", "placa de ferro",
                           "silicio puro", "agua", "kit de habitat"};
    return nomes[static_cast<int>(tipo_)];
}
int Item::valor() const {
    const int valores[] = {Settings::valor_minerio_ferro, Settings::valor_silicio_bruto,
        Settings::valor_gelo, Settings::valor_placa_ferro, Settings::valor_silicio_puro,
        Settings::valor_agua, Settings::valor_kit_habitat};
    return valores[static_cast<int>(tipo_)];
}
