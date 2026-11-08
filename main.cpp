#include "Fabrica.h"
#include "Interface.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>

static bool lerInteiro(std::istream& origem, int& valor) {
    std::string texto;
    if (!(origem >> texto))
        return false;
    std::istringstream numero(texto);
    char extra;
    return (numero >> valor) && !(numero >> extra);
}

static bool lerNomeFicheiro(std::istream& origem, std::string& nome) {
    origem >> std::ws;
    if (origem.peek() == '"') {
        origem.get();
        if (!std::getline(origem, nome, '"') || origem.eof())
            return false;
    } else if (!(origem >> nome)) {
        return false;
    }
    std::string extra;
    return !nome.empty() && !(origem >> extra);
}

static bool processarLinha(const std::string& linha, Fabrica& fabrica,
                           const Interface& interface, std::ostream& saida) {
    std::istringstream parametros(linha);
    std::string opcao, extra, erro;
    if (!(parametros >> opcao))
        return true;
    if (opcao == "fim") {
        if (parametros >> extra)
            saida << "Erro: fim nao recebe parametros.\n";
        else {
            saida << "Fim.\n";
            return false;
        }
    } else if (opcao == "fabrica") {
        int linhas = 0, colunas = 0;
        if (!lerInteiro(parametros, linhas) || !lerInteiro(parametros, colunas) ||
            (parametros >> extra))
            saida << "Erro: usa fabrica <linhas> <colunas>, com dois inteiros.\n";
        else if (!fabrica.criarAleatoria(linhas, colunas, erro))
            saida << "Erro: " << erro << '\n';
        else
            interface.mostrarFabrica(fabrica, saida);
    } else if (opcao == "carrega") {
        std::string nome;
        if (!lerNomeFicheiro(parametros, nome))
            saida << "Erro: usa carrega <ficheiro>; usa aspas se o caminho tiver espacos.\n";
        else if (!fabrica.carregarFicheiro(nome, erro))
            saida << "Erro: " << erro << '\n';
        else
            interface.mostrarFabrica(fabrica, saida);
    } else if (opcao == "lposicao") {
        std::string coordenadas;
        int raio = 0;
        if (!(parametros >> coordenadas)) {
            saida << "Erro: usa lposicao <lc> [raio].\n";
            return true;
        }
        parametros >> std::ws;
        if (!parametros.eof() && (!lerInteiro(parametros, raio) || (parametros >> extra))) {
            saida << "Erro: o raio deve ser um inteiro nao negativo.\n";
            return true;
        }
        if (!fabrica.criada())
            saida << "Erro: cria primeiro a fabrica.\n";
        else if (!Posicao::formatoValido(coordenadas))
            saida << "Erro: a posicao deve ter duas letras minusculas (ex.: aa).\n";
        else if (raio < 0)
            saida << "Erro: o raio deve ser um inteiro nao negativo.\n";
        else {
            const Posicao centro = Posicao::deTexto(coordenadas);
            if (!fabrica.contem(centro))
                saida << "Erro: posicao fora da fabrica.\n";
            else
                interface.listarTerreno(fabrica, centro, raio, saida);
        }
    } else {
        saida << "Erro: opcao desconhecida. Usa fabrica, carrega, lposicao ou fim.\n";
    }
    return true;
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    Fabrica fabrica;
    Interface interface;
    interface.mostrarMenu(std::cout);
    std::string linha;
    while (std::cout << "> " && std::getline(std::cin, linha)) {
        if (!processarLinha(linha, fabrica, interface, std::cout))
            return 0;
    }
    if (std::cin.bad()) {
        std::cerr << "Erro: falha ao ler a entrada.\n";
        return 1;
    }
    std::cout << "Fim.\n";

}
