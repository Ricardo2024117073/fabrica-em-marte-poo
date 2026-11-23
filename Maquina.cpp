#include "Maquina.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>
Maquina::Maquina(const Posicao& posicao, char direcao) : posicao_(posicao), direcao_(direcao) {}
Maquina::~Maquina() { delete item_; }
Posicao Maquina::posicao() const { return posicao_; }
char Maquina::direcao() const { return direcao_; }
void Maquina::rodar(char direcao) { if (direcaoValida(direcao)) direcao_ = direcao; }
bool Maquina::direcaoValida(char d) { return d=='c' || d=='b' || d=='e' || d=='d'; }
bool Maquina::tipoValido(char t) { return t=='p' || t=='t' || t=='r' || t=='o' || t=='s' || t=='l'; }
int Maquina::custoTipo(char t) {
    switch(t) {
    case 'p': return Settings::perfuradora_custo;
    case 't': return Settings::transportador_custo;
    case 'r': return Settings::refinaria_custo;
    case 'o': return Settings::oficina_custo;
    case 's': return Settings::silo_custo;
    case 'l': return Settings::lancador_custo;
    default: return 0;
    }
}
char Maquina::simbolo() const { return static_cast<char>(tipo()-'a'+'A'); }
bool Maquina::receber(Item*, long long) { return false; }
std::string Maquina::conteudo() const { return item_ ? item_->nome() : "vazio"; }
std::string Maquina::configuracao() const { return "melhorias: 0"; }
std::string Maquina::descricao() const {
    std::string titulo = nome();
    if (!titulo.empty() && titulo[0] >= 'a' && titulo[0] <= 'z')
        titulo[0] = static_cast<char>(titulo[0] - 'a' + 'A');
    std::string texto = titulo + " em " + posicao_.texto() + " - direcao: " + direcao_ +
        ", engenheiros: 0, conteudo: " + conteudo() + ";";
    const std::string detalhes = configuracao();
    if (!detalhes.empty()) {
        if (detalhes[0] != '\n') texto += " ";
        texto += detalhes;
    }
    return texto;
}
bool Maquina::entregar(Fabrica& f, long long instante) {
    if (!item_ || entrada_ >= instante) return false;
    if (!f.entregar(*this, item_)) { f.registarBloqueio(); return false; }
    item_ = nullptr;
    return true;
}
char Perfuradora::tipo() const { return 'p'; }
std::string Perfuradora::nome() const { return "perfuradora"; }
std::string Perfuradora::configuracao() const {
    return "progresso: "+std::to_string(progresso_)+"/"+std::to_string(Settings::perfuradora_periodo)+
        ", perda: "+std::to_string(Settings::perfuradora_prob_perda)+"%, Melhorias: 0";
}
void Perfuradora::atuar(Fabrica& f, long long instante) {
    if (item_) { entregar(f, instante); return; }
    if (Settings::perfuradora_capacidade < 1) return;
    Terreno terreno;
    if (!f.terreno(posicao(), terreno) || !terreno.deposito()) { progresso_=0; return; }
    ++progresso_;
    if (progresso_ < Settings::perfuradora_periodo) return;
    progresso_=0;
    Item* extraido=f.extrair(posicao());
    if (!extraido) return;
    if (std::rand()%100 < Settings::perfuradora_prob_perda) {
        delete extraido;
        f.registarPerda();
    } else { item_=extraido; entrada_=instante; }
}
char Transportador::tipo() const { return 't'; }
std::string Transportador::nome() const { return "transportador"; }
char Transportador::simbolo() const {
    if (item_) return item_->simbolo();
    switch(direcao()) { case 'c': return '^'; case 'b': return 'v'; case 'e': return '<'; default: return '>'; }
}
bool Transportador::receber(Item* item, long long instante) {
    if (!item || item_ || Settings::transportador_capacidade < 1) return false;
    item_=item; entrada_=instante; return true;
}
void Transportador::atuar(Fabrica& f, long long instante) { entregar(f, instante); }
char Refinaria::tipo() const { return 'r'; }
std::string Refinaria::nome() const { return "refinaria"; }
void Refinaria::atuar(Fabrica&, long long) {}
std::string Refinaria::configuracao() const { return ""; }
char Oficina::tipo() const { return 'o'; }
std::string Oficina::nome() const { return "oficina"; }
void Oficina::atuar(Fabrica&, long long) {}
std::string Oficina::configuracao() const { return "\nMelhorias: 0"; }
char Lancador::tipo() const { return 'l'; }
std::string Lancador::nome() const { return "lancador"; }
void Lancador::atuar(Fabrica&, long long) {}
std::string Lancador::configuracao() const { return "\nMelhorias: 0"; }

Maquina::Maquina(const Maquina& outra)
    : posicao_(outra.posicao_), direcao_(outra.direcao_),
      item_(outra.item_ ? new Item(*outra.item_) : nullptr), entrada_(outra.entrada_) {}
Maquina& Maquina::operator=(const Maquina& outra) {
    if (this == &outra) return *this;
    Item* copia = outra.item_ ? new Item(*outra.item_) : nullptr;
    delete item_;
    item_ = copia;
    posicao_ = outra.posicao_;
    direcao_ = outra.direcao_;
    entrada_ = outra.entrada_;
    return *this;
}

Perfuradora::Perfuradora(const Posicao& posicao, char direcao) : Maquina(posicao, direcao) {}
Maquina* Perfuradora::clone() const { return new Perfuradora(*this); }

Transportador::Transportador(const Posicao& posicao, char direcao) : Maquina(posicao, direcao) {}
Maquina* Transportador::clone() const { return new Transportador(*this); }

Refinaria::Refinaria(const Posicao& posicao, char direcao) : Maquina(posicao, direcao) {}
Maquina* Refinaria::clone() const { return new Refinaria(*this); }

Oficina::Oficina(const Posicao& posicao, char direcao) : Maquina(posicao, direcao) {}
Maquina* Oficina::clone() const { return new Oficina(*this); }

Lancador::Lancador(const Posicao& posicao, char direcao) : Maquina(posicao, direcao) {}
Maquina* Lancador::clone() const { return new Lancador(*this); }
