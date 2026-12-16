#include "Analisador.h"
#include "ComandoAjuda.h"
#include "ComandoAtribui.h"
#include "ComandoAvanca.h"
#include "ComandoCarrega.h"
#include "ComandoCompra.h"
#include "ComandoContrata.h"
#include "ComandoDespede.h"
#include "ComandoEstado.h"
#include "ComandoExecuta.h"
#include "ComandoFabrica.h"
#include "ComandoFim.h"
#include "ComandoGrava.h"
#include "ComandoLposicao.h"
#include "ComandoMelhora.h"
#include "ComandoRecupera.h"
#include "ComandoRoda.h"
#include "ComandoVende.h"
#include <sstream>

Comando *Analisador::criar(const std::string &nome) {
    if (nome == "fabrica")
        return new ComandoFabrica();
    if (nome == "carrega")
        return new ComandoCarrega();
    if (nome == "compra")
        return new ComandoCompra();
    if (nome == "vende")
        return new ComandoVende();
    if (nome == "roda")
        return new ComandoRoda();
    if (nome == "avanca")
        return new ComandoAvanca();
    if (nome == "estado")
        return new ComandoEstado();
    if (nome == "lposicao")
        return new ComandoLposicao();
    if (nome == "melhora")
        return new ComandoMelhora();
    if (nome == "contrata")
        return new ComandoContrata();
    if (nome == "atribui")
        return new ComandoAtribui();
    if (nome == "despede")
        return new ComandoDespede();
    if (nome == "grava")
        return new ComandoGrava();
    if (nome == "recupera")
        return new ComandoRecupera();
    if (nome == "executa")
        return new ComandoExecuta();
    if (nome == "ajuda")
        return new ComandoAjuda();
    if (nome == "fim")
        return new ComandoFim();
    return nullptr;
}

Comando *Analisador::analisar(const std::string &linha, std::string &erro) {
    erro.clear();
    std::istringstream parametros(linha);
    std::string nome;
    if (!(parametros >> nome))
        return nullptr;
    Comando *comando = criar(nome);
    if (!comando) {
        erro = "Comando desconhecido. Usa ajuda.";
        return nullptr;
    }
    if (!comando->validar(parametros)) {
        erro = "Parametros invalidos. Usa " + comando->sintaxe() + ". Consulta ajuda " + nome + ".";
        delete comando;
        return nullptr;
    }
    return comando;
}

bool Analisador::executarFluxo(std::istream &entrada, Fabrica &fabrica, const Interface &interface,
                               std::ostream &saida, bool interativo) {
    std::string linha;
    bool primeira = true;
    while (true) {
        if (interativo)
            saida << "> ";
        if (!std::getline(entrada, linha))
            break;
        if (primeira && linha.size() >= 3 && static_cast<unsigned char>(linha[0]) == 0xEF &&
            static_cast<unsigned char>(linha[1]) == 0xBB && static_cast<unsigned char>(linha[2]) == 0xBF)
            linha.erase(0, 3);
        primeira = false;
        std::string erro;
        Comando *cmd = analisar(linha, erro);
        if (!cmd) {
            if (!erro.empty())
                saida << "Erro: " << erro << '\n';
            continue;
        }
        bool continuar = true;
        if (cmd->precisaFabrica() && !fabrica.criada())
            saida << "Erro: cria primeiro a fabrica.\n";
        else
            continuar = cmd->executa(fabrica, interface, saida);
        delete cmd;
        if (!continuar)
            return false;
    }
    if (entrada.bad())
        saida << "Erro: falha ao ler o fluxo de comandos.\n";
    return true;
}
