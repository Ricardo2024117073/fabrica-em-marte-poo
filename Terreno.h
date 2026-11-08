#ifndef POO_2627_TERRENO_H
#define POO_2627_TERRENO_H

#include <string>

enum class TipoTerreno { Solo, Cratera, Ferro, Silicio, Gelo, Invalido };

class Terreno {
public:
    explicit Terreno(TipoTerreno tipo = TipoTerreno::Solo, int quantidade = 0);
    TipoTerreno tipo() const;
    int quantidade() const;
    bool deposito() const;
    char simbolo() const;
    std::string descricao() const;
    static bool simboloMapaValido(char simbolo);
    static TipoTerreno tipoDoMapa(char simbolo);

private:
    TipoTerreno tipo_;
    int quantidade_;
};

#endif
