#include "Fabrica.h"
#include "Settings.h"
#include <fstream>
#include <sstream>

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
               std::to_string((Settings::fabrica_max_linhas < 26 ? Settings::fabrica_max_linhas : 26)) + " linhas e 1.." +
               std::to_string((Settings::fabrica_max_colunas < 26 ? Settings::fabrica_max_colunas : 26)) + " colunas.";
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
    for (int i = 0; i < capacidade; ++i)
        posicoes[i] = i;
    for (int i = capacidade - 1; i > 0; --i) {
        std::uniform_int_distribution<int> escolher(0, i);
        const int j = escolher(gerador_);
        const int anterior = posicoes[i];
        posicoes[i] = posicoes[j];
        posicoes[j] = anterior;
    }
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
    std::istringstream numeroLinhas(textoLinhas), numeroColunas(textoColunas);
    char resto;
    if (!(numeroLinhas >> nl) || (numeroLinhas >> resto) ||
        !(numeroColunas >> nc) || (numeroColunas >> resto)) {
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
    return criada() && posicao.valida() && posicao.linha() < linhas_ && posicao.coluna() < colunas_;
}

bool Fabrica::terreno(const Posicao& posicao, Terreno& resultado) const {
    if (!contem(posicao))
        return false;
    resultado = terrenos_[static_cast<std::size_t>(posicao.linha() * colunas_ + posicao.coluna())];
    return true;
}

std::vector<Posicao> Fabrica::posicoesNaArea(const Posicao& centro, int raio) const {
    std::vector<Posicao> resultado;
    if (!contem(centro) || raio < 0)
        return resultado;
    const int maiorDimensao = linhas_ > colunas_ ? linhas_ : colunas_;
    if (raio > maiorDimensao)
        raio = maiorDimensao;
    int inicioLinha = centro.linha() - raio;
    int fimLinha = centro.linha() + raio;
    int inicioColuna = centro.coluna() - raio;
    int fimColuna = centro.coluna() + raio;
    if (inicioLinha < 0) inicioLinha = 0;
    if (inicioColuna < 0) inicioColuna = 0;
    if (fimLinha >= linhas_) fimLinha = linhas_ - 1;
    if (fimColuna >= colunas_) fimColuna = colunas_ - 1;
    for (int l = inicioLinha; l <= fimLinha; ++l)
        for (int c = inicioColuna; c <= fimColuna; ++c)
            resultado.emplace_back(l, c);
    return resultado;
}
