#include "Fabrica.h"
#include "Settings.h"
#include <algorithm>
#include <charconv>
#include <fstream>
#include <numeric>
#include <sstream>
#include <stdexcept>

Fabrica::Fabrica() : Fabrica(std::random_device{}()) {}

Fabrica::Fabrica(unsigned int semente)
    : creditos_(Settings::fabrica_creditos_iniciais), gerador_(semente) {}

bool Fabrica::criada() const { return !terrenos_.empty(); }
int Fabrica::linhas() const { return linhas_; }
int Fabrica::colunas() const { return colunas_; }
int Fabrica::creditos() const { return creditos_; }

bool Fabrica::dimensoesValidas(int linhas, int colunas, std::string& erro) {
    if (linhas < 1 || colunas < 1 || linhas > Settings::fabrica_max_linhas ||
        colunas > Settings::fabrica_max_colunas || linhas > 26 || colunas > 26) {
        erro = "Dimensoes invalidas. Limites: 1.." +
               std::to_string(std::min(Settings::fabrica_max_linhas, 26)) + " linhas e 1.." +
               std::to_string(std::min(Settings::fabrica_max_colunas, 26)) + " colunas.";
        return false;
    }
    return true;
}

bool Fabrica::quantidadesValidas(std::string& erro) {
    if (Settings::deposito_quantidade_min < 1 ||
        Settings::deposito_quantidade_max < Settings::deposito_quantidade_min) {
        erro = "Intervalo de quantidades de deposito invalido em Settings.";
        return false;
    }
    return true;
}

Terreno Fabrica::criarTerreno(TipoTerreno tipo) {
    if (tipo == TipoTerreno::Solo || tipo == TipoTerreno::Cratera)
        return Terreno(tipo);
    std::uniform_int_distribution<int> quantidade(Settings::deposito_quantidade_min,
                                                  Settings::deposito_quantidade_max);
    return Terreno(tipo, quantidade(gerador_));
}

void Fabrica::assumirTerrenos(int linhas, int colunas, std::vector<Terreno>& terrenos) {
    terrenos_.swap(terrenos);
    linhas_ = linhas;
    colunas_ = colunas;
}

bool Fabrica::criarAleatoria(int linhas, int colunas, std::string& erro) {
    erro.clear();
    if (criada()) {
        erro = "A fabrica ja foi criada. As dimensoes nao podem mudar.";
        return false;
    }
    if (!dimensoesValidas(linhas, colunas, erro) || !quantidadesValidas(erro))
        return false;
    const int quantidades[] = {Settings::fabrica_num_crateras,
                              Settings::fabrica_num_depositos_ferro,
                              Settings::fabrica_num_depositos_silicio,
                              Settings::fabrica_num_depositos_gelo};
    const TipoTerreno tipos[] = {TipoTerreno::Cratera, TipoTerreno::Ferro,
                                TipoTerreno::Silicio, TipoTerreno::Gelo};
    long long total = 0;
    for (int quantidade : quantidades) {
        if (quantidade < 0) {
            erro = "Numero de crateras ou depositos negativo em Settings.";
            return false;
        }
        total += quantidade;
    }
    const int capacidade = linhas * colunas;
    if (total > capacidade) {
        erro = "Area insuficiente: Settings exige " + std::to_string(total) +
               " posicoes para crateras e depositos.";
        return false;
    }

    std::vector<Terreno> novos(static_cast<std::size_t>(capacidade));
    std::vector<int> posicoes(static_cast<std::size_t>(capacidade));
    std::iota(posicoes.begin(), posicoes.end(), 0);
    std::shuffle(posicoes.begin(), posicoes.end(), gerador_);
    std::size_t proxima = 0;
    for (int tipo = 0; tipo < 4; ++tipo)
        for (int n = 0; n < quantidades[tipo]; ++n)
            novos[static_cast<std::size_t>(posicoes[proxima++])] = criarTerreno(tipos[tipo]);

    assumirTerrenos(linhas, colunas, novos);
    return true;
}

bool Fabrica::carregarFicheiro(const std::string& nome, std::string& erro) {
    erro.clear();
    if (criada()) {
        erro = "A fabrica ja foi criada. Nao e possivel carregar outro mapa.";
        return false;
    }
    std::ifstream ficheiro(nome);
    if (!ficheiro) {
        erro = "Nao foi possivel abrir o mapa: " + nome;
        return false;
    }
    return carregar(ficheiro, erro);
}

bool Fabrica::carregar(std::istream& origem, std::string& erro) {
    erro.clear();
    if (criada()) {
        erro = "A fabrica ja foi criada. Nao e possivel carregar outro mapa.";
        return false;
    }
    std::string linha;
    if (!std::getline(origem, linha)) {
        erro = "Falta a primeira linha com as dimensoes do mapa.";
        return false;
    }
    std::istringstream cabecalho(linha);
    int nl = 0, nc = 0;
    std::string textoLinhas, textoColunas, extra;
    if (!(cabecalho >> textoLinhas >> textoColunas) || (cabecalho >> extra)) {
        erro = "O cabecalho deve conter apenas dois inteiros: linhas colunas.";
        return false;
    }
    const auto resultadoLinhas = std::from_chars(textoLinhas.data(),
        textoLinhas.data() + textoLinhas.size(), nl);
    const auto resultadoColunas = std::from_chars(textoColunas.data(),
        textoColunas.data() + textoColunas.size(), nc);
    if (resultadoLinhas.ec != std::errc{} || resultadoColunas.ec != std::errc{} ||
        resultadoLinhas.ptr != textoLinhas.data() + textoLinhas.size() ||
        resultadoColunas.ptr != textoColunas.data() + textoColunas.size()) {
        erro = "As dimensoes do mapa devem ser inteiros validos.";
        return false;
    }
    if (!dimensoesValidas(nl, nc, erro) || !quantidadesValidas(erro))
        return false;

    std::vector<Terreno> novos;
    novos.reserve(static_cast<std::size_t>(nl * nc));
    for (int l = 0; l < nl; ++l) {
        if (!std::getline(origem, linha)) {
            erro = "Faltam linhas de terreno no mapa.";
            return false;
        }
        if (!linha.empty() && linha.back() == '\r')
            linha.pop_back();
        if (linha.size() != static_cast<std::size_t>(nc)) {
            erro = "A linha " + std::to_string(l + 2) + " deve ter exatamente " +
                   std::to_string(nc) + " caracteres.";
            return false;
        }
        for (char simbolo : linha) {
            if (!Terreno::simboloMapaValido(simbolo)) {
                erro = "Simbolo invalido na linha " + std::to_string(l + 2) +
                       ". Permitidos: . # % $ ~";
                return false;
            }
            novos.push_back(criarTerreno(Terreno::tipoDoMapa(simbolo)));
        }
    }
    if (std::getline(origem, linha)) {
        erro = "O mapa tem linhas a mais.";
        return false;
    }
    if (origem.bad()) {
        erro = "Erro de leitura do mapa.";
        return false;
    }
    // So publica o terreno depois de validar o ficheiro completo.
    assumirTerrenos(nl, nc, novos);
    return true;
}

bool Fabrica::contem(const Posicao& posicao) const {
    return criada() && posicao.linha() < linhas_ && posicao.coluna() < colunas_;
}

const Terreno& Fabrica::terreno(const Posicao& posicao) const {
    if (!contem(posicao))
        throw std::out_of_range("Posicao fora da fabrica.");
    return terrenos_[static_cast<std::size_t>(posicao.linha() * colunas_ + posicao.coluna())];
}

std::vector<Posicao> Fabrica::posicoesNaArea(const Posicao& centro, int raio) const {
    if (!contem(centro))
        throw std::out_of_range("Posicao fora da fabrica.");
    if (raio < 0)
        throw std::invalid_argument("O raio nao pode ser negativo.");
    // Um raio maior do que a fabrica tem o mesmo resultado e evita overflow.
    raio = std::min(raio, std::max(linhas_, colunas_));
    std::vector<Posicao> resultado;
    for (int l = std::max(0, centro.linha() - raio);
         l <= std::min(linhas_ - 1, centro.linha() + raio); ++l)
        for (int c = std::max(0, centro.coluna() - raio);
             c <= std::min(colunas_ - 1, centro.coluna() + raio); ++c)
            resultado.emplace_back(l, c);
    return resultado;
}
