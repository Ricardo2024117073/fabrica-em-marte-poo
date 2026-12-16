#include "Oficina.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>

char Oficina::tipo() const { return 'o'; }

std::string Oficina::nome() const { return "oficina"; }

#include "KitHabitat.h"
int Oficina::periodo() const {
    return duracao(Settings::oficina_duracao - getMelhorias() * Settings::oficina_melhoria_reducao_duracao);
}
int Oficina::custoMelhoria() const {
    return getMelhorias() < Settings::oficina_melhoria_max ? Settings::oficina_melhoria_custo : -1;
}
bool Oficina::completa() const {
    return placas_ == Settings::oficina_receita_placas_ferro &&
           silicio_ == Settings::oficina_receita_silicio_puro && agua_ == Settings::oficina_receita_agua;
}
bool Oficina::receber(Item *item, long long t) {
    if (!item || kits_)
        return false;
    const char tipo = item->simbolo();
    if (tipo == 'p' && placas_ < Settings::oficina_receita_placas_ferro)
        ++placas_;
    else if (tipo == 'i' && silicio_ < Settings::oficina_receita_silicio_puro)
        ++silicio_;
    else if (tipo == 'a' && agua_ < Settings::oficina_receita_agua)
        ++agua_;
    else
        return false;
    // Os ingredientes iguais ficam representados pela respetiva quantidade.
    delete item;
    registarEntrada(t);
    return true;
}
void Oficina::atuar(Fabrica &f, long long t) {
    if (kits_) {
        if (!getItem())
            substituirItem(new KitHabitat(), getEntrada());
        if (entregar(f, t))
            --kits_;
        return;
    }
    if (!completa() || getEntrada() >= t || ++progresso_ < periodo())
        return;
    placas_ = silicio_ = agua_ = progresso_ = 0;
    kits_ = Settings::oficina_receita_kits_produzidos;
    registarEntrada(t);
    f.registarProducao();
}
std::string Oficina::conteudo() const {
    return "placas: " + std::to_string(placas_) + ", silicio puro: " + std::to_string(silicio_) +
           ", agua: " + std::to_string(agua_) + ", kits: " + std::to_string(kits_);
}
std::string Oficina::configuracao() const {
    return "progresso: " + std::to_string(progresso_) + "/" + std::to_string(periodo()) +
           ", melhorias: " + std::to_string(getMelhorias());
}

Oficina::Oficina(const Posicao &posicao, char direcao) : Maquina(posicao, direcao) {}

Maquina *Oficina::clone() const { return new Oficina(*this); }
