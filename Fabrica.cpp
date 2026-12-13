#include "Perfuradora.h"
#include "Transportador.h"
#include "Refinaria.h"
#include "Oficina.h"
#include "Lancador.h"
#include "Solo.h"
#include "Cratera.h"
#include "Deposito.h"
#include "MinerioFerro.h"
#include "SilicioBruto.h"
#include "Gelo.h"
#include "PlacaFerro.h"
#include "SilicioPuro.h"
#include "Agua.h"
#include "KitHabitat.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <limits>
#include "Silo.h"

Fabrica::Fabrica() : creditos_(Settings::fabrica_creditos_iniciais) {}

Fabrica::~Fabrica() {
    for (int i=0; i<linhas_*colunas_; ++i) delete maquinas_[i];
    delete[] maquinas_;
    libertarTerrenos(terrenos_, linhas_*colunas_);
}

bool Fabrica::criada() const { return terrenos_ != nullptr; }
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

void Fabrica::libertarTerrenos(Terreno** terrenos, int total) {
    if (terrenos) for (int i=0; i<total; ++i) delete terrenos[i];
    delete[] terrenos;
}
Terreno* Fabrica::criarTerreno(char simbolo) {
    if (simbolo == '.' || simbolo == ' ') return new Solo();
    if (simbolo == '#') return new Cratera();
    const int intervalo = Settings::deposito_quantidade_max - Settings::deposito_quantidade_min + 1;
    const int quantidade = Settings::deposito_quantidade_min + std::rand() % intervalo;
    if (simbolo == '%') return new Deposito(MinerioFerro(), quantidade);
    if (simbolo == '$') return new Deposito(SilicioBruto(), quantidade);
    if (simbolo == '~') return new Deposito(Gelo(), quantidade);
    return nullptr;
}
void Fabrica::assumirTerrenos(int linhas, int colunas, Terreno** novosTerrenos) {
    Maquina** novasMaquinas = new Maquina*[linhas * colunas]{};
    terrenos_ = novosTerrenos;
    maquinas_ = novasMaquinas;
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

    Terreno** novos = new Terreno*[capacidade]{};
    int* posicoes = nullptr;
    try {
        posicoes = new int[capacidade];
        for (int i=0; i<capacidade; ++i) posicoes[i]=i;
        for (int i=capacidade-1; i>0; --i) {
            const int j=std::rand()%(i+1);
            const int anterior=posicoes[i];
            posicoes[i]=posicoes[j];
            posicoes[j]=anterior;
        }
        int proxima=0;
        for (int tipo=0; tipo<4; ++tipo)
            for (int n=0; n<quantidades[tipo]; ++n)
                novos[posicoes[proxima++]]=criarTerreno(tipos[tipo]);
        for (int i=0; i<capacidade; ++i)
            if (!novos[i]) novos[i]=new Solo();
        assumirTerrenos(linhas, colunas, novos);
    } catch (...) {
        delete[] posicoes;
        libertarTerrenos(novos, capacidade);
        throw;
    }
    delete[] posicoes;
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
    if (linha.size() >= 3 &&
        static_cast<unsigned char>(linha[0]) == 0xEF &&
        static_cast<unsigned char>(linha[1]) == 0xBB &&
        static_cast<unsigned char>(linha[2]) == 0xBF)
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
    if (!(numeroLinhas >> nl) || (numeroLinhas >> resto) ||
        !(numeroColunas >> nc) || (numeroColunas >> resto)) {
        erro = "As dimensoes do mapa devem ser inteiros validos.";
        return false;
    }
    if (!dimensoesValidas(nl, nc, erro) || !quantidadesValidas(erro))
        return false;

    Terreno** novos = new Terreno*[nl * nc]{};
    try {
        int indice = 0;

        for (int l = 0; l < nl; ++l) {
            if (!std::getline(origem, linha)) {
                erro = "Faltam linhas de terreno no mapa.";
                libertarTerrenos(novos, nl*nc);
                return false;
            }
            if (!linha.empty() && linha.back() == '\r')
                linha.pop_back();
            if (linha.size() != static_cast<std::size_t>(nc)) {
                erro = "A linha " + std::to_string(l + 2) + " deve ter exatamente " +
                       std::to_string(nc) + " caracteres.";
                libertarTerrenos(novos, nl*nc);
                return false;
            }
            for (char simbolo : linha) {
                if (!Terreno::simboloMapaValido(simbolo)) {
                    erro = "Simbolo invalido na linha " + std::to_string(l + 2) +
                           ". Permitidos: . # % $ ~";
                    libertarTerrenos(novos, nl*nc);
                    return false;
                }
                novos[indice++] = criarTerreno(simbolo);
            }
        }
        if (std::getline(origem, linha)) {
            erro = "O mapa tem linhas a mais.";
            libertarTerrenos(novos, nl*nc);
            return false;
        }
        if (origem.bad()) {
            erro = "Erro de leitura do mapa.";
            libertarTerrenos(novos, nl*nc);
            return false;
        }

        assumirTerrenos(nl, nc, novos);
    } catch (...) {
        libertarTerrenos(novos, nl*nc);
        throw;
    }
    return true;
}

bool Fabrica::contem(const Posicao& posicao) const {
    return criada() && posicao.valida() && posicao.linha() < linhas_ && posicao.coluna() < colunas_;
}

const Terreno* Fabrica::terreno(const Posicao& posicao) const {
    return contem(posicao) ? terrenos_[posicao.linha()*colunas_+posicao.coluna()] : nullptr;
}

Posicao* Fabrica::posicoesNaArea(const Posicao& centro, int raio, int& total) const {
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
    if (inicioLinha < 0) inicioLinha = 0;
    if (inicioColuna < 0) inicioColuna = 0;
    if (fimLinha >= linhas_) fimLinha = linhas_ - 1;
    if (fimColuna >= colunas_) fimColuna = colunas_ - 1;

    total = (fimLinha - inicioLinha + 1) * (fimColuna - inicioColuna + 1);
    Posicao* resultado = new Posicao[total];
    int idx = 0;
    for (int l = inicioLinha; l <= fimLinha; ++l)
        for (int c = inicioColuna; c <= fimColuna; ++c)
            resultado[idx++] = Posicao(l, c);

    return resultado;
}
long long Fabrica::instante() const { return instante_; }
int Fabrica::numeroMaquinas() const { return numeroMaquinas_; }
Maquina* Fabrica::procurar(const Posicao& p) const {
    return contem(p) ? maquinas_[p.linha()*colunas_+p.coluna()] : nullptr;
}
const Maquina* Fabrica::maquina(const Posicao& p) const { return procurar(p); }
bool Fabrica::comprar(char tipo, const Posicao& p, char dir, std::string& erro) {
    erro.clear();
    if (!contem(p)) erro="Posicao fora da fabrica ou fabrica por criar.";
    else if (!Maquina::tipoValido(tipo) || !Maquina::direcaoValida(dir)) erro="Tipo ou direcao invalido.";
    else if (procurar(p)) erro="A posicao ja tem uma maquina.";
    else if (!terrenos_[p.linha()*colunas_+p.coluna()]->permiteMaquina()) erro="Nao pode comprar numa cratera.";
    else if (creditos_ < Maquina::custoTipo(tipo)) erro="Creditos insuficientes.";
    if (!erro.empty()) return false;
    Maquina* nova=nullptr;
    switch(tipo) {
    case 'p': nova=new Perfuradora(p,dir); break;
    case 't': nova=new Transportador(p,dir); break;
    case 'r': nova=new Refinaria(p,dir); break;
    case 'o': nova=new Oficina(p,dir); break;
    case 's': nova=new Silo(p,dir); break;
    case 'l': nova=new Lancador(p,dir); break;
    }
    maquinas_[p.linha()*colunas_+p.coluna()]=nova;
    creditos_-=Maquina::custoTipo(tipo);
    ++numeroMaquinas_;
    return true;
}
bool Fabrica::vender(const Posicao& p, std::string& erro) {
    erro.clear();
    Maquina* m=procurar(p);
    if (!m) { erro="Nao existe maquina nessa posicao."; return false; }
    creditos_+=Maquina::custoTipo(m->tipo())*Settings::maquina_percentagem_venda/100;
    delete m;
    maquinas_[p.linha()*colunas_+p.coluna()]=nullptr;
    --numeroMaquinas_;
    return true;
}
bool Fabrica::rodar(const Posicao& p, char dir, std::string& erro) {
    erro.clear();
    Maquina* m=procurar(p);
    if (!m || !Maquina::direcaoValida(dir)) { erro="Maquina inexistente ou direcao invalida."; return false; }
    m->rodar(dir);
    return true;
}
bool Fabrica::avancar(std::string& erro) {
    erro.clear();
    if (!criada()) { erro="Cria primeiro a fabrica."; return false; }
    if (instante_==std::numeric_limits<long long>::max()) { erro="Limite do contador de instantes atingido."; return false; }
    ++instante_;
    extraidos_=entregues_=perdidos_=bloqueios_=0;
    esgotados_.clear();
    for (int i=0; i<linhas_*colunas_; ++i)
        if (maquinas_[i]) maquinas_[i]->atuar(*this, instante_);
    return true;
}
bool Fabrica::entregar(const Maquina& origem, Item* item) {
    int l=origem.posicao().linha(), c=origem.posicao().coluna();
    switch(origem.direcao()) { case 'c': --l; break; case 'b': ++l; break; case 'e': --c; break; case 'd': ++c; break; }
    Maquina* destino=procurar(Posicao(l,c));
    if (!destino || !destino->receber(item, instante_)) return false;
    ++entregues_;
    return true;
}
Item* Fabrica::extrair(const Posicao& p) {
    if (!contem(p)) return nullptr;
    Terreno*& t=terrenos_[p.linha()*colunas_+p.coluna()];
    if (!t->deposito() || t->quantidade()==0) return nullptr;
    Solo* solo = nullptr;
    std::string esgotados = esgotados_;
    if (t->quantidade()==1) {
        if (!esgotados.empty()) esgotados+=", ";
        esgotados+=p.texto();
        solo=new Solo();
    }
    Item* resultado=nullptr;
    try { resultado=t->extrair(); }
    catch (...) { delete solo; throw; }
    if (!resultado) { delete solo; return nullptr; }
    ++extraidos_;
    if (solo) {
        delete t;
        t=solo;
        esgotados_.swap(esgotados);
    }
    return resultado;
}
void Fabrica::registarPerda() { ++perdidos_; }
void Fabrica::registarBloqueio() { ++bloqueios_; }
std::string Fabrica::resumo() const {
    return "Extraidos: "+std::to_string(extraidos_)+"\nEntregas: "+std::to_string(entregues_)+
        "\nPerdidos: "+std::to_string(perdidos_)+"\nBloqueadas: "+std::to_string(bloqueios_)+
        "\nEsgotados: "+(esgotados_.empty()?"nenhum":esgotados_);
}
void Fabrica::estado(std::ostream& saida) const {
    saida << "Instante: " << instante_ << "\nCreditos: " << creditos_ << "\nMaquinas: " << numeroMaquinas_ << '\n';
    for (int i=0; i<linhas_*colunas_; ++i)
        if (maquinas_[i]) saida << maquinas_[i]->descricao() << '\n';
    saida << "Total Engenheiros: 0\nItens enviados para a Terra desde o inicio:\n";
    MinerioFerro ferro; SilicioBruto silicio; Gelo gelo; PlacaFerro placa;
    SilicioPuro puro; Agua agua; KitHabitat kit;
    const Item* itens[] = {&ferro, &silicio, &gelo, &placa, &puro, &agua, &kit};
    for (const Item* item : itens) saida << item->nome() << ": 0\n";
    saida << "No ultimo instante:\n" << resumo() << '\n';
}

Fabrica::Fabrica(const Fabrica& outra)
    : linhas_(outra.linhas_), colunas_(outra.colunas_), creditos_(outra.creditos_),
      instante_(outra.instante_), numeroMaquinas_(outra.numeroMaquinas_),
      extraidos_(outra.extraidos_), entregues_(outra.entregues_),
      perdidos_(outra.perdidos_), bloqueios_(outra.bloqueios_), esgotados_(outra.esgotados_) {
    if (!outra.criada()) return;
    try {
        terrenos_ = new Terreno*[linhas_ * colunas_]{};
        maquinas_ = new Maquina*[linhas_ * colunas_]{};
        for (int i = 0; i < linhas_ * colunas_; ++i) {
            terrenos_[i] = outra.terrenos_[i]->clone();
            if (outra.maquinas_[i]) maquinas_[i] = outra.maquinas_[i]->clone();
        }
    } catch (...) {
        if (maquinas_)
            for (int i = 0; i < linhas_ * colunas_; ++i) delete maquinas_[i];
        delete[] maquinas_;
        libertarTerrenos(terrenos_, linhas_*colunas_);
        throw;
    }
}
Fabrica& Fabrica::operator=(const Fabrica& outra) {
    if (this == &outra) return *this;
    Fabrica copia(outra);
    // A copia fica com os recursos anteriores e liberta-os no seu destrutor.
    int anterior_linhas_ = linhas_;
    linhas_ = copia.linhas_;
    copia.linhas_ = anterior_linhas_;
    int anterior_colunas_ = colunas_;
    colunas_ = copia.colunas_;
    copia.colunas_ = anterior_colunas_;
    int anterior_creditos_ = creditos_;
    creditos_ = copia.creditos_;
    copia.creditos_ = anterior_creditos_;
    Terreno** anterior_terrenos_ = terrenos_;
    terrenos_ = copia.terrenos_;
    copia.terrenos_ = anterior_terrenos_;
    Maquina** anterior_maquinas_ = maquinas_;
    maquinas_ = copia.maquinas_;
    copia.maquinas_ = anterior_maquinas_;
    long long anterior_instante_ = instante_;
    instante_ = copia.instante_;
    copia.instante_ = anterior_instante_;
    int anterior_numeroMaquinas_ = numeroMaquinas_;
    numeroMaquinas_ = copia.numeroMaquinas_;
    copia.numeroMaquinas_ = anterior_numeroMaquinas_;
    int anterior_extraidos_ = extraidos_;
    extraidos_ = copia.extraidos_;
    copia.extraidos_ = anterior_extraidos_;
    int anterior_entregues_ = entregues_;
    entregues_ = copia.entregues_;
    copia.entregues_ = anterior_entregues_;
    int anterior_perdidos_ = perdidos_;
    perdidos_ = copia.perdidos_;
    copia.perdidos_ = anterior_perdidos_;
    int anterior_bloqueios_ = bloqueios_;
    bloqueios_ = copia.bloqueios_;
    copia.bloqueios_ = anterior_bloqueios_;
    esgotados_.swap(copia.esgotados_);
    return *this;
}
