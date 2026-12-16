#include "ComandoAjuda.h"
#include "Analisador.h"

bool ComandoAjuda::validar(std::istream &p) {
    if (!nomeOpcional(p, comando_) || !semMais(p))
        return false;
    if (comando_.empty())
        return true;
    Comando *comando = Analisador::criar(comando_);
    const bool conhecido = comando != nullptr;
    delete comando;
    return conhecido;
}

std::string ComandoAjuda::sintaxe() const { return "ajuda [comando]"; }

std::string ComandoAjuda::ajuda() const {
    return sintaxe() +
           "\ncomando: nome de um comando, opcional."
           "\nSem nome lista todas as sintaxes; com nome mostra parametros, efeito, falhas e exemplo."
           "\nFalha: com nome desconhecido ou parametros a mais."
           "\nExemplo: ajuda compra.";
}

bool ComandoAjuda::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    const char *nomesComandos[] = {"fabrica", "carrega",  "compra",  "vende",    "roda",    "avanca",
                                   "estado",  "lposicao", "melhora", "contrata", "atribui", "despede",
                                   "grava",   "recupera", "executa", "ajuda",    "fim"};
    (void)f;
    (void)i;
    if (!comando_.empty()) {
        Comando *c = Analisador::criar(comando_);
        if (!c)
            s << "Erro: comando desconhecido.\n";
        else {
            s << c->ajuda() << '\n';
            delete c;
        }
    } else {
        for (const char *nome : nomesComandos) {
            Comando *c = Analisador::criar(nome);
            s << c->sintaxe() << '\n';
            delete c;
        }
    }
    return true;
}

bool ComandoAjuda::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoAjuda::nomeOpcional(std::istream &p, std::string &nome) {
    p >> std::ws;
    nome.clear();
    if (p.eof())
        return true;
    return static_cast<bool>(p >> nome);
}
bool ComandoAjuda::precisaFabrica() const { return false; }
