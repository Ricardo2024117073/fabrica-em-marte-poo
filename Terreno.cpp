#include "Terreno.h"

Terreno::Terreno(TipoTerreno tipo, int quantidade)
    : tipo_(tipo), quantidade_(quantidade) {
    if (quantidade < 0 || (!deposito() && quantidade != 0))
        tipo_ = TipoTerreno::Invalido;
}

TipoTerreno Terreno::tipo() const { return tipo_; }
int Terreno::quantidade() const { return quantidade_; }

bool Terreno::deposito() const {
    return tipo_ == TipoTerreno::Ferro || tipo_ == TipoTerreno::Silicio ||
           tipo_ == TipoTerreno::Gelo;
}

char Terreno::simbolo() const {
    switch (tipo_) {
    case TipoTerreno::Solo: return ' ';
    case TipoTerreno::Cratera: return '#';
    case TipoTerreno::Ferro: return '%';
    case TipoTerreno::Silicio: return '$';
    case TipoTerreno::Gelo: return '~';
    case TipoTerreno::Invalido: return '?';
    }
    return ' ';
}

std::string Terreno::descricao() const {
    switch (tipo_) {
    case TipoTerreno::Solo: return "solo";
    case TipoTerreno::Cratera: return "cratera";
    case TipoTerreno::Ferro: return "deposito de ferro";
    case TipoTerreno::Silicio: return "deposito de silicio";
    case TipoTerreno::Gelo: return "deposito de gelo";
    case TipoTerreno::Invalido: return "terreno invalido";
    }
    return "terreno desconhecido";
}

bool Terreno::simboloMapaValido(char simbolo) {
    return simbolo == '.' || simbolo == '#' || simbolo == '%' ||
           simbolo == '$' || simbolo == '~';
}

TipoTerreno Terreno::tipoDoMapa(char simbolo) {
    switch (simbolo) {
    case '.': return TipoTerreno::Solo;
    case '#': return TipoTerreno::Cratera;
    case '%': return TipoTerreno::Ferro;
    case '$': return TipoTerreno::Silicio;
    case '~': return TipoTerreno::Gelo;
    default: return TipoTerreno::Invalido;
    }
}
