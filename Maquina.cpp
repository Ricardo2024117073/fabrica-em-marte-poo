#include "Maquina.h"
#include "Fabrica.h"
#include "Settings.h"
#include <algorithm>
int Maquina::duracao(int base) const {
    return std::max(Settings::maquina_duracao_minima,
                    base - static_cast<int>(equipa_.size()) * Settings::engenheiro_reducao_duracao);
}

Maquina::Maquina(const Posicao &posicao, char direcao) : posicao_(posicao), direcao_(direcao) {}

Maquina::~Maquina() { delete item_; }

int Maquina::getMelhorias() const { return melhorias_; }
const Item *Maquina::getItem() const { return item_; }
long long Maquina::getEntrada() const { return entrada_; }

void Maquina::substituirItem(Item *novo, long long instante) {
    if (item_ != novo)
        delete item_;
    item_ = novo;
    entrada_ = instante;
}

void Maquina::registarEntrada(long long instante) { entrada_ = instante; }

Posicao Maquina::posicao() const { return posicao_; }

char Maquina::direcao() const { return direcao_; }

void Maquina::rodar(char direcao) {
    if (direcaoValida(direcao))
        direcao_ = direcao;
}

bool Maquina::direcaoValida(char d) { return d == 'c' || d == 'b' || d == 'e' || d == 'd'; }

bool Maquina::tipoValido(char t) {
    return t == 'p' || t == 't' || t == 'r' || t == 'o' || t == 's' || t == 'l';
}

int Maquina::custoTipo(char t) {
    switch (t) {
    case 'p':
        return Settings::perfuradora_custo;
    case 't':
        return Settings::transportador_custo;
    case 'r':
        return Settings::refinaria_custo;
    case 'o':
        return Settings::oficina_custo;
    case 's':
        return Settings::silo_custo;
    case 'l':
        return Settings::lancador_custo;
    default:
        return 0;
    }
}

char Maquina::simbolo() const { return static_cast<char>(tipo() - 'a' + 'A'); }

bool Maquina::receber(Item *, long long) { return false; }

std::string Maquina::conteudo() const { return item_ ? item_->nome() : "vazio"; }

std::string Maquina::configuracao() const { return "melhorias: 0"; }

std::string Maquina::descricao() const {
    std::string titulo = nome();
    if (!titulo.empty() && titulo[0] >= 'a' && titulo[0] <= 'z')
        titulo[0] = static_cast<char>(titulo[0] - 'a' + 'A');
    std::string texto = titulo + " em " + posicao_.texto() + " - direcao: " + direcao_ +
                        ", engenheiros: " + std::to_string(equipa_.size());
    for (int id : equipa_)
        texto += " #" + std::to_string(id);
    texto += ", conteudo: " + conteudo() + ";";
    const std::string detalhes = configuracao();
    if (!detalhes.empty()) {
        if (detalhes[0] != '\n')
            texto += " ";
        texto += detalhes;
    }
    return texto;
}

bool Maquina::entregar(Fabrica &f, long long instante) {
    if (!item_ || entrada_ >= instante)
        return false;
    if (!f.entregar(*this, item_)) {
        f.registarBloqueio();
        return false;
    }
    item_ = nullptr;
    return true;
}

Maquina::Maquina(const Maquina &outra)
    : posicao_(outra.posicao_), direcao_(outra.direcao_), equipa_(outra.equipa_),
      melhorias_(outra.melhorias_), item_(outra.item_ ? outra.item_->clone() : nullptr),
      entrada_(outra.entrada_) {}
Maquina &Maquina::operator=(const Maquina &outra) {
    if (this == &outra)
        return *this;
    equipa_ = outra.equipa_;
    melhorias_ = outra.melhorias_;
    Item *copia = outra.item_ ? outra.item_->clone() : nullptr;
    delete item_;
    item_ = copia;
    posicao_ = outra.posicao_;
    direcao_ = outra.direcao_;
    entrada_ = outra.entrada_;
    return *this;
}
