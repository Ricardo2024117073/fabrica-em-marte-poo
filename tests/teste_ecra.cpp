#include "Ecra.h"
#include <climits>
#include <iostream>
#include <sstream>
#include <stdexcept>

static std::string conteudo(const Ecra& ecra) {
    std::ostringstream saida;
    ecra.mostra(saida);
    return saida.str();
}

static void verificar(bool condicao, const char* mensagem) {
    if (!condicao)
        throw std::runtime_error(mensagem);
}

int main() {
    try {
        Ecra ecra(3, 5);
        std::ostringstream escritaPrematura;
        auto* consola = std::cout.rdbuf(escritaPrematura.rdbuf());
        ecra.escrever(0, 0, 'x');
        ecra.moldura(0, 0, 3, 5);
        ecra.limpar();
        std::cout.rdbuf(consola);
        verificar(escritaPrematura.str().empty(), "Saida antes de mostra");
        verificar(conteudo(ecra) == "     \n     \n     \n", "Inicializacao");
        ecra.moldura(0, 0, 3, 5);
        ecra.escrever(1, 1, "abc");
        verificar(conteudo(ecra) == "+---+\n|abc|\n+---+\n", "Moldura e texto");
        ecra.limpar();
        ecra.escrever(0, -2, "abcdefghi");
        ecra.escrever(1, 4, "xy");
        ecra.escrever(-1, 0, 'z');
        ecra.escrever(INT_MAX, INT_MAX, "fora");
        verificar(conteudo(ecra) == "cdefg\n    x\n     \n", "Recorte seguro");
        ecra.limpar();
        ecra.escrever("a\nb");
        ecra.escrever('c');
        verificar(conteudo(ecra) == "a    \nbc   \n     \n", "Cursor e nova linha");
        ecra.limpar();
        ecra.moldura(-1, -1, 3, 4);
        verificar(conteudo(ecra) == "  |  \n--+  \n     \n", "Moldura recortada");
        ecra.moldura(INT_MAX, INT_MAX, INT_MAX, INT_MAX);
        ecra.moldura(0, 0, 0, 5);
        verificar(conteudo(ecra) == "  |  \n--+  \n     \n", "Moldura fora dos limites");
        Ecra maximo(INT_MAX, INT_MAX);
        verificar(maximo.linhas() == Settings::ecra_max_linhas &&
                  maximo.colunas() == Settings::ecra_max_colunas, "Limites Settings");
        verificar(conteudo(maximo).size() == static_cast<std::size_t>(
                      Settings::ecra_max_linhas * (Settings::ecra_max_colunas + 1)),
                  "Dimensao da saida");
        Ecra minimo(0, -1);
        minimo.moldura(0, 0, 1, 1);
        verificar(conteudo(minimo) == "+\n", "Dimensao minima");
        std::cout << "Testes Ecra: OK\n";
    } catch (const std::exception& erro) {
        std::cerr << erro.what() << '\n';
        return 1;
    }
}
