#include "ComandoFabrica.h"
#include "Settings.h"
#include <sstream>

bool ComandoFabrica::validar(std::istream &p) {
    return lerInteiro(p, linhas_) && lerInteiro(p, colunas_) && linhas_ > 0 && colunas_ > 0 &&
           linhas_ <= Settings::fabrica_max_linhas && colunas_ <= Settings::fabrica_max_colunas &&
           linhas_ <= 26 && colunas_ <= 26 && semMais(p);
}

std::string ComandoFabrica::sintaxe() const { return "fabrica <nl> <nc>"; }

std::string ComandoFabrica::ajuda() const {
    return sintaxe() + "\nnl: numero de linhas, inteiro positivo ate ao limite de Settings (maximo 26)."
                       "\nnc: numero de colunas, inteiro positivo ate ao limite de Settings (maximo 26)."
                       "\nCria terreno aleatorio."
                       "\nFalha se ja existe fabrica ou nao cabem as crateras e depositos."
                       "\nExemplo: fabrica 12 20.";
}

bool ComandoFabrica::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    std::string erro;
    if (f.criarAleatoria(linhas_, colunas_, erro))
        i.mostrarFabrica(f, s);
    else
        s << "Erro: " << erro << '\n';
    return true;
}

bool ComandoFabrica::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoFabrica::lerInteiro(std::istream &p, int &valor) {
    std::string texto;
    if (!(p >> texto))
        return false;
    std::istringstream numero(texto);
    char extra;
    return (numero >> valor) && !(numero >> extra);
}
bool ComandoFabrica::precisaFabrica() const { return false; }
