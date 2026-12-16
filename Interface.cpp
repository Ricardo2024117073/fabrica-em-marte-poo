#include "Interface.h"
#include "Ecra.h"
#include <ostream>
#include <sstream>

void Interface::mostrarFabrica(const Fabrica &fabrica, std::ostream &saida) const {
    if (!fabrica.criada()) {
        saida << "Erro: ainda nao existe fabrica.\n";
        return;
    }
    const int larguraFabrica = fabrica.colunas() + 4;
    const int colunaPainel = larguraFabrica + 2;
    const int larguraPainel = 34;
    const int alturaPainel = 17;
    const int altura = (fabrica.linhas() + 3 > alturaPainel ? fabrica.linhas() + 3 : alturaPainel);
    const int largura = colunaPainel + larguraPainel;
    if (altura > Settings::ecra_max_linhas || largura > Settings::ecra_max_colunas) {
        saida << "Erro: o ecra definido em Settings nao comporta a fabrica e o painel.\n";
        return;
    }

    Ecra ecra(altura, largura);
    ecra.moldura(0, 0, fabrica.linhas() + 3, larguraFabrica);
    for (int c = 0; c < fabrica.colunas(); ++c)
        ecra.escrever(1, c + 2, static_cast<char>('A' + c));
    for (int l = 0; l < fabrica.linhas(); ++l) {
        ecra.escrever(l + 2, 1, static_cast<char>('A' + l));
        for (int c = 0; c < fabrica.colunas(); ++c) {
            const Terreno *terreno = fabrica.terreno(Posicao(l, c));
            if (terreno)
                ecra.escrever(l + 2, c + 2,
                              fabrica.maquina(Posicao(l, c)) ? fabrica.maquina(Posicao(l, c))->simbolo()
                                                             : terreno->simbolo());
        }
    }
    ecra.moldura(0, colunaPainel, alturaPainel, larguraPainel);
    ecra.escrever(1, colunaPainel + 2, "Instante: " + std::to_string(fabrica.instante()));
    ecra.escrever(2, colunaPainel + 2, "Creditos: " + std::to_string(fabrica.creditos()));
    ecra.escrever(3, colunaPainel + 2, "Maquinas: " + std::to_string(fabrica.numeroMaquinas()));
    ecra.escrever(4, colunaPainel + 2, "Engenheiros: " + std::to_string(fabrica.numeroEngenheiros()));
    ecra.escrever(6, colunaPainel + 2, "No ultimo instante:");
    std::istringstream resumo(fabrica.resumo());
    std::string linha;
    int l = 7;
    while (std::getline(resumo, linha) && l < alturaPainel - 1)
        ecra.escrever(l++, colunaPainel + 2, linha.substr(0, larguraPainel - 4));
    ecra.mostra(saida);
}

void Interface::listarTerreno(const Fabrica &fabrica, const Posicao &centro, int raio,
                              std::ostream &saida) const {
    if (!fabrica.contem(centro) || raio < 0) {
        saida << "Erro: posicao ou raio invalido.\n";
        return;
    }
    int total = 0;
    Posicao *posicoes = fabrica.posicoesNaArea(centro, raio, total);
    if (posicoes == nullptr)
        return;

    for (int i = 0; i < total; ++i) {
        const Terreno *terreno = fabrica.terreno(posicoes[i]);
        if (!terreno)
            break;
        saida << posicoes[i].texto() << ": " << terreno->descricao();
        if (terreno->deposito())
            saida << " (" << terreno->quantidade() << " unidades)";
        saida << '\n';
        const Maquina *maquina = fabrica.maquina(posicoes[i]);
        if (maquina)
            saida << "  " << maquina->descricao() << '\n';
    }
    delete[] posicoes;
}

void Interface::mostrarMenu(std::ostream &saida) const {
    saida << "Fabrica em Marte - POO 2026/2027\n"
          << "Escreve 'ajuda' para ver os comandos disponiveis ou 'fim' para sair.\n";
}