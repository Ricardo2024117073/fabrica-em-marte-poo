#include "Aplicacao.h"
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>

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

void Aplicacao::executar(std::istream& entrada, std::ostream& saida) {
    interface_.mostrarMenu(saida);
    std::string linha;
    while (saida << "> " && std::getline(entrada, linha)) {
        try {
            if (!processarLinha(linha, saida))
                return;
        } catch (const std::invalid_argument& erro) {
            saida << "Erro: " << erro.what() << '\n';
        } catch (const std::out_of_range& erro) {
            saida << "Erro: " << erro.what() << '\n';
        }
    }
    if (entrada.bad())
        throw std::runtime_error("Falha ao ler a entrada.");
    saida << "Fim.\n";
}

bool Aplicacao::processarLinha(const std::string& linha, std::ostream& saida) {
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
        else if (!fabrica_.criarAleatoria(linhas, colunas, erro))
            saida << "Erro: " << erro << '\n';
        else
            interface_.mostrarFabrica(fabrica_, saida);
    } else if (opcao == "carrega") {
        std::string nome;
        if (!lerNomeFicheiro(parametros, nome))
            saida << "Erro: usa carrega <ficheiro>; usa aspas se o caminho tiver espacos.\n";
        else if (!fabrica_.carregarFicheiro(nome, erro))
            saida << "Erro: " << erro << '\n';
        else
            interface_.mostrarFabrica(fabrica_, saida);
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
        if (!fabrica_.criada())
            saida << "Erro: cria primeiro a fabrica.\n";
        else if (!Posicao::formatoValido(coordenadas))
            saida << "Erro: a posicao deve ter duas letras minusculas (ex.: aa).\n";
        else if (raio < 0)
            saida << "Erro: o raio deve ser um inteiro nao negativo.\n";
        else {
            const Posicao centro = Posicao::deTexto(coordenadas);
            if (!fabrica_.contem(centro))
                saida << "Erro: posicao fora da fabrica.\n";
            else
                interface_.listarTerreno(fabrica_, centro, raio, saida);
        }
    } else {
        saida << "Erro: opcao desconhecida. Usa fabrica, carrega, lposicao ou fim.\n";
    }
    return true;
}
