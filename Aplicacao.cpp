#include "Aplicacao.h"
#include <charconv>
#include <iomanip>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>

static bool lerInteiro(std::istream& origem, int& valor) {
    std::string texto;
    if (!(origem >> texto))
        return false;
    const auto resultado = std::from_chars(texto.data(), texto.data() + texto.size(), valor);
    return resultado.ec == std::errc{} && resultado.ptr == texto.data() + texto.size();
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
    if (opcao == "0") {
        if (parametros >> extra)
            saida << "Erro: a opcao 0 nao recebe parametros.\n";
        else {
            saida << "Fim.\n";
            return false;
        }
    } else if (opcao == "1") {
        int linhas = 0, colunas = 0;
        if (!lerInteiro(parametros, linhas) || !lerInteiro(parametros, colunas) ||
            (parametros >> extra))
            saida << "Erro: usa 1 <linhas> <colunas>, com dois inteiros.\n";
        else if (!fabrica_.criarAleatoria(linhas, colunas, erro))
            saida << "Erro: " << erro << '\n';
        else
            interface_.mostrarFabrica(fabrica_, saida);
    } else if (opcao == "2") {
        std::string nome;
        if (!(parametros >> std::quoted(nome, '"', '\0')) || nome.empty() ||
            (parametros >> extra))
            saida << "Erro: usa 2 <ficheiro>; usa aspas se o caminho tiver espacos.\n";
        else if (!fabrica_.carregarFicheiro(nome, erro))
            saida << "Erro: " << erro << '\n';
        else
            interface_.mostrarFabrica(fabrica_, saida);
    } else if (opcao == "3") {
        std::string coordenadas;
        int raio = 0;
        if (!(parametros >> coordenadas)) {
            saida << "Erro: usa 3 <lc> [raio].\n";
            return true;
        }
        parametros >> std::ws;
        if (!parametros.eof() && (!lerInteiro(parametros, raio) || (parametros >> extra))) {
            saida << "Erro: o raio deve ser um inteiro nao negativo.\n";
            return true;
        }
        if (!fabrica_.criada())
            saida << "Erro: cria primeiro a fabrica.\n";
        else
            interface_.listarTerreno(fabrica_, Posicao::deTexto(coordenadas), raio, saida);
    } else {
        saida << "Erro: opcao desconhecida. Usa 1, 2, 3 ou 0.\n";
    }
    return true;
}
