#ifndef POO_2627_APLICACAO_H
#define POO_2627_APLICACAO_H

#include <iosfwd>
#include "Fabrica.h"
#include "Interface.h"

class Aplicacao {
public:
    void executar(std::istream& entrada, std::ostream& saida);

private:
    Fabrica fabrica_;
    Interface interface_;
    bool processarLinha(const std::string& linha, std::ostream& saida);
};

#endif
