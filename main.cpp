#include "Ecra.h"
#include <iostream>

int main() {
    // Demonstracao inicial do utilitario; ainda nao representa uma fabrica.
    Ecra ecra;
    ecra.moldura(0, 0, ecra.linhas(), ecra.colunas());
    ecra.escrever(2, 2, "POO 2026/2027 - Meta 1");
    ecra.escrever(4, 2, "Demonstracao da classe Ecra.");
    ecra.escrever(6, 2, "Proximo passo: criacao e apresentacao do terreno.");
    ecra.mostra(std::cout);
}
