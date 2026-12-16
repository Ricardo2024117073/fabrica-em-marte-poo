#include "Fabrica.h"
#include "Agua.h"
#include "Cratera.h"
#include "Deposito.h"
#include "Gelo.h"
#include "KitHabitat.h"
#include "Lancador.h"
#include "MinerioFerro.h"
#include "Oficina.h"
#include "Perfuradora.h"
#include "PlacaFerro.h"
#include "Refinaria.h"
#include "Settings.h"
#include "SilicioBruto.h"
#include "SilicioPuro.h"
#include "Silo.h"
#include "Solo.h"
#include "Transportador.h"
#include <cstdlib>
#include <fstream>
#include <limits>
#include <sstream>

Fabrica::Fabrica() : creditos_(Settings::fabrica_creditos_iniciais) {}

Fabrica::~Fabrica() {
    for (int i = 0; i < linhas_ * colunas_; ++i)
        delete maquinas_[i];
    delete[] maquinas_;
    libertarTerrenos(terrenos_, linhas_ * colunas_);
}

bool Fabrica::criada() const { return terrenos_ != nullptr; }
int Fabrica::linhas() const { return linhas_; }
int Fabrica::colunas() const { return colunas_; }
int Fabrica::creditos() const { return creditos_; }

bool Fabrica::dimensoesValidas(int linhas, int colunas, std::string &erro) {
    if (linhas < 1 || colunas < 1 || linhas > Settings::fabrica_max_linhas ||
        colunas > Settings::fabrica_max_colunas || linhas > 26 || colunas > 26) {
        erro = "Dimensoes invalidas. Limites: 1.." +
               std::to_string((Settings::fabrica_max_linhas < 26 ? Settings::fabrica_max_linhas : 26)) +
               " linhas e 1.." +
               std::to_string((Settings::fabrica_max_colunas < 26 ? Settings::fabrica_max_colunas : 26)) +
               " colunas.";
        return false;
    }
    return true;
}

bool Fabrica::quantidadesValidas(std::string &erro) {
    if (Settings::deposito_quantidade_min < 1 ||
        Settings::deposito_quantidade_max < Settings::deposito_quantidade_min) {
        erro = "Intervalo de quantidades de deposito invalido em Settings.";
        return false;
    }
    return true;
}

void Fabrica::libertarTerrenos(Terreno **terrenos, int total) {
    if (terrenos)
        for (int i = 0; i < total; ++i)
            delete terrenos[i];
    delete[] terrenos;
}
Terreno *Fabrica::criarTerreno(char simbolo) {
    if (simbolo == '.' || simbolo == ' ')
        return new Solo();
    if (simbolo == '#')
        return new Cratera();
    const int intervalo = Settings::deposito_quantidade_max - Settings::deposito_quantidade_min + 1;
    const int quantidade = Settings::deposito_quantidade_min + std::rand() % intervalo;
    if (simbolo == '%')
        return new Deposito(MinerioFerro(), quantidade);
    if (simbolo == '$')
        return new Deposito(SilicioBruto(), quantidade);
    if (simbolo == '~')
        return new Deposito(Gelo(), quantidade);
    return nullptr;
}
void Fabrica::assumirTerrenos(int linhas, int colunas, Terreno **novosTerrenos) {
    Maquina **novasMaquinas = new Maquina *[linhas * colunas] {};
    terrenos_ = novosTerrenos;
    maquinas_ = novasMaquinas;
    linhas_ = linhas;
    colunas_ = colunas;
}

bool Fabrica::criarAleatoria(int linhas, int colunas, std::string &erro) {
    erro.clear();
    if (criada()) {
        erro = "A fabrica ja foi criada. As dimensoes nao podem mudar.";
        return false;
    }
    if (!dimensoesValidas(linhas, colunas, erro) || !quantidadesValidas(erro))
        return false;

    const int quantidades[] = {Settings::fabrica_num_crateras, Settings::fabrica_num_depositos_ferro,
                               Settings::fabrica_num_depositos_silicio, Settings::fabrica_num_depositos_gelo};
    const char tipos[] = {'#', '%', '$', '~'};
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

    Terreno **novos = new Terreno *[capacidade] {};
    int *posicoes = nullptr;
    try {
        posicoes = new int[capacidade];
        for (int i = 0; i < capacidade; ++i)
            posicoes[i] = i;
        for (int i = capacidade - 1; i > 0; --i) {
            const int j = std::rand() % (i + 1);
            const int anterior = posicoes[i];
            posicoes[i] = posicoes[j];
            posicoes[j] = anterior;
        }
        int proxima = 0;
        for (int tipo = 0; tipo < 4; ++tipo)
            for (int n = 0; n < quantidades[tipo]; ++n)
                novos[posicoes[proxima++]] = criarTerreno(tipos[tipo]);
        for (int i = 0; i < capacidade; ++i)
            if (!novos[i])
                novos[i] = new Solo();
        assumirTerrenos(linhas, colunas, novos);
    } catch (...) {
        delete[] posicoes;
        libertarTerrenos(novos, capacidade);
        throw;
    }
    delete[] posicoes;
    return true;
}

bool Fabrica::carregarFicheiro(const std::string &nome, std::string &erro) {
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

bool Fabrica::carregar(std::istream &origem, std::string &erro) {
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
    if (linha.size() >= 3 && static_cast<unsigned char>(linha[0]) == 0xEF &&
        static_cast<unsigned char>(linha[1]) == 0xBB && static_cast<unsigned char>(linha[2]) == 0xBF)
        linha.erase(0, 3);
    std::istringstream cabecalho(linha);
    int nl = 0, nc = 0;
    std::string textoLinhas, textoColunas, extra;
    if (!(cabecalho >> textoLinhas >> textoColunas) || (cabecalho >> extra)) {
        erro = "O cabecalho deve conter apenas dois inteiros: linhas colunas.";
        return false;
    }
    std::istringstream numeroLinhas(textoLinhas), numeroColunas(textoColunas);
    char resto;
    if (!(numeroLinhas >> nl) || (numeroLinhas >> resto) || !(numeroColunas >> nc) ||
        (numeroColunas >> resto)) {
        erro = "As dimensoes do mapa devem ser inteiros validos.";
        return false;
    }
    if (!dimensoesValidas(nl, nc, erro) || !quantidadesValidas(erro))
        return false;

    Terreno **novos = new Terreno *[nl * nc] {};
    try {
        int indice = 0;

        for (int l = 0; l < nl; ++l) {
            if (!std::getline(origem, linha)) {
                erro = "Faltam linhas de terreno no mapa.";
                libertarTerrenos(novos, nl * nc);
                return false;
            }
            if (!linha.empty() && linha.back() == '\r')
                linha.pop_back();
            if (linha.size() != static_cast<std::size_t>(nc)) {
                erro = "A linha " + std::to_string(l + 2) + " deve ter exatamente " + std::to_string(nc) +
                       " caracteres.";
                libertarTerrenos(novos, nl * nc);
                return false;
            }
            for (char simbolo : linha) {
                if (!Terreno::simboloMapaValido(simbolo)) {
                    erro = "Simbolo invalido na linha " + std::to_string(l + 2) + ". Permitidos: . # % $ ~";
                    libertarTerrenos(novos, nl * nc);
                    return false;
                }
                novos[indice++] = criarTerreno(simbolo);
            }
        }
        if (std::getline(origem, linha)) {
            erro = "O mapa tem linhas a mais.";
            libertarTerrenos(novos, nl * nc);
            return false;
        }
        if (origem.bad()) {
            erro = "Erro de leitura do mapa.";
            libertarTerrenos(novos, nl * nc);
            return false;
        }

        assumirTerrenos(nl, nc, novos);
    } catch (...) {
        libertarTerrenos(novos, nl * nc);
        throw;
    }
    return true;
}

bool Fabrica::contem(const Posicao &posicao) const {
    return criada() && posicao.valida() && posicao.linha() < linhas_ && posicao.coluna() < colunas_;
}

const Terreno *Fabrica::terreno(const Posicao &posicao) const {
    return contem(posicao) ? terrenos_[posicao.linha() * colunas_ + posicao.coluna()] : nullptr;
}

Posicao *Fabrica::posicoesNaArea(const Posicao &centro, int raio, int &total) const {
    total = 0;
    if (!contem(centro) || raio < 0)
        return nullptr;

    const int maiorDimensao = linhas_ > colunas_ ? linhas_ : colunas_;
    if (raio > maiorDimensao)
        raio = maiorDimensao;

    int inicioLinha = centro.linha() - raio;
    int fimLinha = centro.linha() + raio;
    int inicioColuna = centro.coluna() - raio;
    int fimColuna = centro.coluna() + raio;
    if (inicioLinha < 0)
        inicioLinha = 0;
    if (inicioColuna < 0)
        inicioColuna = 0;
    if (fimLinha >= linhas_)
        fimLinha = linhas_ - 1;
    if (fimColuna >= colunas_)
        fimColuna = colunas_ - 1;

    total = (fimLinha - inicioLinha + 1) * (fimColuna - inicioColuna + 1);
    Posicao *resultado = new Posicao[total];
    int idx = 0;
    for (int l = inicioLinha; l <= fimLinha; ++l)
        for (int c = inicioColuna; c <= fimColuna; ++c)
            resultado[idx++] = Posicao(l, c);

    return resultado;
}
long long Fabrica::instante() const { return instante_; }
int Fabrica::numeroMaquinas() const { return numeroMaquinas_; }
Maquina *Fabrica::procurar(const Posicao &p) const {
    return contem(p) ? maquinas_[p.linha() * colunas_ + p.coluna()] : nullptr;
}
const Maquina *Fabrica::maquina(const Posicao &p) const { return procurar(p); }
bool Fabrica::comprar(char tipo, const Posicao &p, char dir, std::string &erro) {
    erro.clear();
    if (!contem(p))
        erro = "Posicao fora da fabrica ou fabrica por criar.";
    else if (!Maquina::tipoValido(tipo) || !Maquina::direcaoValida(dir))
        erro = "Tipo ou direcao invalido.";
    else if (procurar(p))
        erro = "A posicao ja tem uma maquina.";
    else if (!terrenos_[p.linha() * colunas_ + p.coluna()]->permiteMaquina())
        erro = "Nao pode comprar numa cratera.";
    else if (creditos_ < Maquina::custoTipo(tipo))
        erro = "Creditos insuficientes.";
    if (!erro.empty())
        return false;
    Maquina *nova = nullptr;
    switch (tipo) {
    case 'p':
        nova = new Perfuradora(p, dir);
        break;
    case 't':
        nova = new Transportador(p, dir);
        break;
    case 'r':
        nova = new Refinaria(p, dir);
        break;
    case 'o':
        nova = new Oficina(p, dir);
        break;
    case 's':
        nova = new Silo(p, dir);
        break;
    case 'l':
        nova = new Lancador(p, dir);
        break;
    }
    maquinas_[p.linha() * colunas_ + p.coluna()] = nova;
    creditos_ -= Maquina::custoTipo(tipo);
    ++numeroMaquinas_;
    verificarSaldo();
    return true;
}
bool Fabrica::vender(const Posicao &p, std::string &erro) {
    erro.clear();
    Maquina *m = procurar(p);
    if (!m) {
        erro = "Nao existe maquina nessa posicao.";
        return false;
    }
    creditos_ += Maquina::custoTipo(m->tipo()) * Settings::maquina_percentagem_venda / 100;
    delete m;
    maquinas_[p.linha() * colunas_ + p.coluna()] = nullptr;
    --numeroMaquinas_;
    return true;
}
bool Fabrica::rodar(const Posicao &p, char dir, std::string &erro) {
    erro.clear();
    Maquina *m = procurar(p);
    if (!m || !Maquina::direcaoValida(dir)) {
        erro = "Maquina inexistente ou direcao invalida.";
        return false;
    }
    m->rodar(dir);
    return true;
}
bool Fabrica::avancar(std::string &erro) {
    erro.clear();
    if (!criada()) {
        erro = "Cria primeiro a fabrica.";
        return false;
    }
    if (instante_ == std::numeric_limits<long long>::max()) {
        erro = "Limite do contador de instantes atingido.";
        return false;
    }
    ++instante_;
    extraidos_ = entregues_ = perdidos_ = bloqueios_ = 0;
    esgotados_.clear();
    producoes_ = ganhos_ = 0;
    remessa_.clear();
    for (int i = 0; i < linhas_ * colunas_; ++i)
        if (maquinas_[i])
            maquinas_[i]->atuar(*this, instante_);
    salarios_ = numeroEngenheiros() * Settings::engenheiro_salario;
    creditos_ -= salarios_;
    verificarSaldo();
    return true;
}
bool Fabrica::entregar(const Maquina &origem, Item *item) {
    int l = origem.posicao().linha(), c = origem.posicao().coluna();
    switch (origem.direcao()) {
    case 'c':
        --l;
        break;
    case 'b':
        ++l;
        break;
    case 'e':
        --c;
        break;
    case 'd':
        ++c;
        break;
    }
    Maquina *destino = procurar(Posicao(l, c));
    if (!destino || !destino->receber(item, instante_))
        return false;
    ++entregues_;
    return true;
}
Item *Fabrica::extrair(const Posicao &p) {
    if (!contem(p))
        return nullptr;
    Terreno *&t = terrenos_[p.linha() * colunas_ + p.coluna()];
    if (!t->deposito() || t->quantidade() == 0)
        return nullptr;
    Solo *solo = nullptr;
    std::string esgotados = esgotados_;
    if (t->quantidade() == 1) {
        if (!esgotados.empty())
            esgotados += ", ";
        esgotados += p.texto();
        solo = new Solo();
    }
    Item *resultado = nullptr;
    try {
        resultado = t->extrair();
    } catch (...) {
        delete solo;
        throw;
    }
    if (!resultado) {
        delete solo;
        return nullptr;
    }
    ++extraidos_;
    if (solo) {
        delete t;
        t = solo;
        esgotados_.swap(esgotados);
    }
    return resultado;
}
void Fabrica::registarPerda() { ++perdidos_; }
void Fabrica::registarBloqueio() { ++bloqueios_; }
std::string Fabrica::resumo() const {
    return "Extraidos: " + std::to_string(extraidos_) + "\nProducoes: " + std::to_string(producoes_) +
           "\nEnvios: " + remessa_ + " (+" + std::to_string(ganhos_) +
           ")\nSalarios: " + std::to_string(salarios_) + "\nEntregas: " + std::to_string(entregues_) +
           "\nPerdidos: " + std::to_string(perdidos_) + "\nBloqueadas: " + std::to_string(bloqueios_) +
           "\nEsgotados: " + (esgotados_.empty() ? "nenhum" : esgotados_);
}
void Fabrica::estado(std::ostream &saida) const {
    saida << "Instante: " << instante_ << "\nCreditos: " << creditos_ << "\nMaquinas: " << numeroMaquinas_
          << '\n';
    for (int i = 0; i < linhas_ * colunas_; ++i)
        if (maquinas_[i])
            saida << maquinas_[i]->descricao() << '\n';
    saida << "Total Engenheiros: " << numeroEngenheiros() << '\n';
    for (const auto &[id, nome] : engenheiros_) {
        auto m = posto(id);
        saida << "#" << id << " " << nome << " - " << (m ? m->posicao().texto() : "livre") << '\n';
    }
    saida << "Itens enviados para a Terra desde o inicio:\n";
    MinerioFerro ferro;
    SilicioBruto silicio;
    Gelo gelo;
    PlacaFerro placa;
    SilicioPuro puro;
    Agua agua;
    KitHabitat kit;
    const Item *itens[] = {&ferro, &silicio, &gelo, &placa, &puro, &agua, &kit};
    for (const Item *item : itens)
        saida << item->nome() << ": "
              << (enviados_.count(item->simbolo()) ? enviados_.at(item->simbolo()) : 0) << "\n";
    saida << "No ultimo instante:\n" << resumo() << '\n';
}

Fabrica::Fabrica(const Fabrica &outra)
    : engenheiros_(outra.engenheiros_), proximo_(outra.proximo_), enviados_(outra.enviados_),
      producoes_(outra.producoes_), ganhos_(outra.ganhos_), salarios_(outra.salarios_),
      remessa_(outra.remessa_), linhas_(outra.linhas_), colunas_(outra.colunas_), creditos_(outra.creditos_),
      instante_(outra.instante_), numeroMaquinas_(outra.numeroMaquinas_), extraidos_(outra.extraidos_),
      entregues_(outra.entregues_), perdidos_(outra.perdidos_), bloqueios_(outra.bloqueios_),
      esgotados_(outra.esgotados_) {
    if (!outra.criada())
        return;
    try {
        terrenos_ = new Terreno *[linhas_ * colunas_] {};
        maquinas_ = new Maquina *[linhas_ * colunas_] {};
        for (int i = 0; i < linhas_ * colunas_; ++i) {
            terrenos_[i] = outra.terrenos_[i]->clone();
            if (outra.maquinas_[i])
                maquinas_[i] = outra.maquinas_[i]->clone();
        }
    } catch (...) {
        if (maquinas_)
            for (int i = 0; i < linhas_ * colunas_; ++i)
                delete maquinas_[i];
        delete[] maquinas_;
        libertarTerrenos(terrenos_, linhas_ * colunas_);
        throw;
    }
}
Fabrica &Fabrica::operator=(const Fabrica &outra) {
    if (this == &outra)
        return *this;
    Fabrica copia(outra);
    std::swap(engenheiros_, copia.engenheiros_);
    std::swap(proximo_, copia.proximo_);
    std::swap(enviados_, copia.enviados_);
    std::swap(producoes_, copia.producoes_);
    std::swap(ganhos_, copia.ganhos_);
    std::swap(salarios_, copia.salarios_);
    std::swap(remessa_, copia.remessa_);
    std::swap(linhas_, copia.linhas_);
    std::swap(colunas_, copia.colunas_);
    std::swap(creditos_, copia.creditos_);
    std::swap(terrenos_, copia.terrenos_);
    std::swap(maquinas_, copia.maquinas_);
    std::swap(instante_, copia.instante_);
    std::swap(numeroMaquinas_, copia.numeroMaquinas_);
    std::swap(extraidos_, copia.extraidos_);
    std::swap(entregues_, copia.entregues_);
    std::swap(perdidos_, copia.perdidos_);
    std::swap(bloqueios_, copia.bloqueios_);
    std::swap(esgotados_, copia.esgotados_);
    return *this;
}
Maquina *Fabrica::posto(int id) const {
    for (int i = 0; i < linhas_ * colunas_; ++i)
        if (maquinas_[i] && maquinas_[i]->tem(id))
            return maquinas_[i];
    return nullptr;
}
void Fabrica::verificarSaldo() {
    if (creditos_ > 0 || engenheiros_.empty())
        return;
    engenheiros_.clear();
    for (int i = 0; i < linhas_ * colunas_; ++i)
        if (maquinas_[i])
            maquinas_[i]->libertarEquipa();
}
bool Fabrica::contrata(const std::string &nome, std::string &erro) {
    if (creditos_ < Settings::engenheiro_custo_contratacao) {
        erro = "Creditos insuficientes.";
        return false;
    }
    engenheiros_.emplace(proximo_++, nome);
    creditos_ -= Settings::engenheiro_custo_contratacao;
    verificarSaldo();
    return true;
}
bool Fabrica::atribui(int id, const Posicao &p, std::string &erro) {
    if (!engenheiros_.count(id)) {
        erro = "Engenheiro inexistente.";
        return false;
    }
    auto destino = procurar(p);
    if (!destino) {
        erro = "Maquina inexistente.";
        return false;
    }
    auto anterior = posto(id);
    destino->associar(id);
    if (anterior && anterior != destino)
        anterior->retirar(id);
    return true;
}
bool Fabrica::despede(int id, std::string &erro) {
    if (!engenheiros_.erase(id)) {
        erro = "Engenheiro inexistente.";
        return false;
    }
    if (auto m = posto(id))
        m->retirar(id);
    return true;
}
bool Fabrica::melhora(const Posicao &p, std::string &erro) {
    auto m = procurar(p);
    if (!m) {
        erro = "Maquina inexistente.";
        return false;
    }
    int custo = m->custoMelhoria();
    if (custo < 0) {
        erro = "Sem melhorias disponiveis.";
        return false;
    }
    if (creditos_ < custo) {
        erro = "Creditos insuficientes.";
        return false;
    }
    m->melhorar();
    creditos_ -= custo;
    verificarSaldo();
    return true;
}
void Fabrica::enviar(const Item &item) {
    ++enviados_[item.simbolo()];
    remessa_ += item.simbolo();
    ganhos_ += item.valor();
    creditos_ += item.valor();
}
bool Fabrica::grava(const std::string &nome, std::string &) {
    auto &copia = arquivo_[nome];
    copia = *this;
    for (int i = 0; i < linhas_ * colunas_; ++i)
        if (copia.maquinas_[i])
            copia.maquinas_[i]->libertarEquipa();
    return true;
}
bool Fabrica::recupera(const std::string &nome, std::string &erro) {
    auto it = arquivo_.find(nome);
    if (it == arquivo_.end()) {
        erro = "Copia inexistente.";
        return false;
    }
    *this = it->second;
    return true;
}
