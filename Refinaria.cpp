#include "Refinaria.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>

char Refinaria::tipo() const { return 'r'; }

std::string Refinaria::nome() const { return "refinaria"; }

bool Refinaria::receber(Item *item, long long t) {
    if (!item || getItem() || !item->simboloDeposito())
        return false;
    substituirItem(item, t);
    return true;
}
void Refinaria::atuar(Fabrica &f, long long t) {
    if (!getItem() || getEntrada() >= t)
        return;
    if (pronto_) {
        if (entregar(f, t))
            pronto_ = false;
        return;
    }
    if (++progresso_ < duracao(Settings::refinaria_duracao))
        return;
    substituirItem(getItem()->refinar(), t);
    pronto_ = true;
    progresso_ = 0;
    f.registarProducao();
}
std::string Refinaria::configuracao() const {
    return pronto_ ? "produto pronto"
                   : "progresso: " + std::to_string(progresso_) + "/" +
                         std::to_string(duracao(Settings::refinaria_duracao));
}

Refinaria::Refinaria(const Posicao &posicao, char direcao) : Maquina(posicao, direcao) {}

Maquina *Refinaria::clone() const { return new Refinaria(*this); }
