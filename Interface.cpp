#include "Interface.h"
#include "Ecra.h"
#include <algorithm>
#include <ostream>
#include <stdexcept>

void Interface::mostrarFabrica(const Fabrica& fabrica, std::ostream& saida) const {
    if (!fabrica.criada())
        throw std::logic_error("Ainda nao existe fabrica.");
    const int larguraFabrica = fabrica.colunas() + 4;
    const int colunaPainel = larguraFabrica + 2;
    const int larguraPainel = 34;
    const int alturaPainel = 11;
    const int altura = std::max(fabrica.linhas() + 3, alturaPainel);
    const int largura = colunaPainel + larguraPainel;
    if (altura > Settings::ecra_max_linhas || largura > Settings::ecra_max_colunas)
        throw std::runtime_error("O ecra definido em Settings nao comporta a fabrica e o painel.");

    Ecra ecra(altura, largura);
    ecra.moldura(0, 0, fabrica.linhas() + 3, larguraFabrica);
    for (int c = 0; c < fabrica.colunas(); ++c)
        ecra.escrever(1, c + 2, static_cast<char>('A' + c));
    for (int l = 0; l < fabrica.linhas(); ++l) {
        ecra.escrever(l + 2, 1, static_cast<char>('A' + l));
        for (int c = 0; c < fabrica.colunas(); ++c)
            ecra.escrever(l + 2, c + 2, fabrica.terreno(Posicao(l, c)).simbolo());
    }
    ecra.moldura(0, colunaPainel, alturaPainel, larguraPainel);
    ecra.escrever(1, colunaPainel + 2, "Instante: 0");
    ecra.escrever(2, colunaPainel + 2, "Creditos: " + std::to_string(fabrica.creditos()));
    ecra.escrever(3, colunaPainel + 2, "Maquinas: 0");
    ecra.escrever(4, colunaPainel + 2, "Engenheiros: 0");
    ecra.escrever(6, colunaPainel + 2, "No ultimo instante:");
    ecra.escrever(7, colunaPainel + 2, "Sem avancos de tempo (Meta 1).");
    ecra.escrever(9, colunaPainel + 2, "Fabrica criada.");
    ecra.mostra(saida);
}

void Interface::listarTerreno(const Fabrica& fabrica, const Posicao& centro,
                              int raio, std::ostream& saida) const {
    for (const Posicao& posicao : fabrica.posicoesNaArea(centro, raio)) {
        const Terreno& terreno = fabrica.terreno(posicao);
        saida << posicao.texto() << ": " << terreno.descricao();
        if (terreno.deposito())
            saida << " (" << terreno.quantidade() << " unidades)";
        saida << '\n';
    }
}

void Interface::mostrarMenu(std::ostream& saida) const {
    saida << "Fabrica em Marte - POO 2026/2027 - Meta 1\n"
          << "Escreve a operacao e os parametros na mesma linha:\n"
          << "fabrica <linhas> <colunas> - criar terreno aleatorio\n"
          << "carrega <ficheiro>        - criar terreno a partir de mapa\n"
          << "lposicao <lc> [raio]      - consultar terreno (ex.: lposicao aa 1)\n"
          << "fim                       - terminar\n";
}
