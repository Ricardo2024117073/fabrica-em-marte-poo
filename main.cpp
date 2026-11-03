#include "Aplicacao.h"
#include <exception>
#include <iostream>

int main() {
    try {
        Aplicacao aplicacao;
        aplicacao.executar(std::cin, std::cout);
    } catch (const std::exception& erro) {
        std::cerr << "Erro: " << erro.what() << '\n';
        return 1;
    }
}
