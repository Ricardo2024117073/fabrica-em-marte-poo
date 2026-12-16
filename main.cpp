#include "Analisador.h"
#include "Fabrica.h"
#include "Interface.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    Fabrica fabrica;
    Interface interface;

    interface.mostrarMenu(std::cout);
    Analisador::executarFluxo(std::cin, fabrica, interface, std::cout, true);

    if (std::cin.bad()) {
        std::cerr << "Erro: falha ao ler a entrada.\n";
        return 1;
    }
    return 0;
}
