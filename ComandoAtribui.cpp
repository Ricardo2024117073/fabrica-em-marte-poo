#include "ComandoAtribui.h"
#include <sstream>

bool ComandoAtribui::validar(std::istream &p) {
    return lerInteiro(p, id_) && id_ > 0 && lerPosicao(p, posicao_) && semMais(p);
}

std::string ComandoAtribui::sintaxe() const { return "atribui <id> <lc>"; }

std::string ComandoAtribui::ajuda() const {
    return sintaxe() + "\nid: inteiro positivo do engenheiro."
                       "\nlc: duas letras da maquina."
                       "\nmuda a associacao do engenheiro."
                       "\nFalha: sem fabrica, engenheiro ou maquina."
                       "\nExemplo: atribui 2 ab.";
}

bool ComandoAtribui::executa(Fabrica &f, const Interface &i, std::ostream &s) {
    std::string erro;
    if (!f.atribui(id_, posicao_, erro))
        s << "Erro: " << erro << '\n';
    else
        i.mostrarFabrica(f, s);
    return true;
}

bool ComandoAtribui::semMais(std::istream &p) {
    std::string extra;
    return !(p >> extra);
}

bool ComandoAtribui::lerInteiro(std::istream &p, int &valor) {
    std::string texto;
    if (!(p >> texto))
        return false;
    std::istringstream numero(texto);
    char extra;
    return (numero >> valor) && !(numero >> extra);
}

bool ComandoAtribui::lerPosicao(std::istream &p, Posicao &posicao) {
    std::string texto;
    if (!(p >> texto) || !Posicao::formatoValido(texto))
        return false;
    posicao = Posicao::deTexto(texto);
    return true;
}
