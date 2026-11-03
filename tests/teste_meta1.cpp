#include "Aplicacao.h"
#include "Fabrica.h"
#include "Interface.h"
#include "Settings.h"
#include <climits>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

static void verificar(bool condicao, const char* mensagem) {
    if (!condicao)
        throw std::runtime_error(mensagem);
}

static void testarMapas() {
    const std::string invalidos[] = {
        "", "a 2\n..\n", "0 1\n", "27 1\n", "1 27\n", "-1 2\n",
        "999999999999999999999 1\n", "1 1 extra\n.\n", "1 1.0\n.\n",
        "2 2\n..\n", "1 2\n.\n", "1 2\n...\n", "1 2\n.x\n",
        "1 2\n. \n", "1 1\n.\n.\n", "1 1\n.\n\n", "1+1\n.\n"
    };
    for (const auto& texto : invalidos) {
        Fabrica fabrica(1);
        std::istringstream mapa(texto);
        std::string erro;
        verificar(!fabrica.carregar(mapa, erro) && !erro.empty(), "Mapa invalido aceite");
        verificar(!fabrica.criada() && fabrica.linhas() == 0 && fabrica.colunas() == 0,
                  "Erro de mapa alterou o estado");
        std::istringstream valido("1 1\n.");
        verificar(fabrica.carregar(valido, erro) && erro.empty(), "Nao recuperou apos erro");
    }

    Fabrica fabrica(2);
    std::string erro;
    verificar(!fabrica.carregarFicheiro("ficheiro_que_nao_existe_12345.txt", erro),
              "Ficheiro inexistente aceite");
    std::istringstream mapa("2 5\r\n.#%$~\r\n.....\r\n");
    verificar(fabrica.carregar(mapa, erro), "Mapa valido CRLF rejeitado");
    const char simbolos[] = {' ', '#', '%', '$', '~'};
    for (int c = 0; c < 5; ++c) {
        const Terreno& terreno = fabrica.terreno(Posicao(0, c));
        verificar(terreno.simbolo() == simbolos[c], "Tipo do mapa incorreto");
        if (c >= 2)
            verificar(terreno.quantidade() >= Settings::deposito_quantidade_min &&
                      terreno.quantidade() <= Settings::deposito_quantidade_max,
                      "Quantidade fora de Settings");
        else
            verificar(terreno.quantidade() == 0, "Solo/cratera tem quantidade");
    }
    verificar(fabrica.creditos() == Settings::fabrica_creditos_iniciais, "Creditos iniciais");
    verificar(!fabrica.criarAleatoria(12, 20, erro), "Recriacao aceite");
    std::istringstream outro("1 1\n.");
    verificar(!fabrica.carregar(outro, erro), "Segundo mapa aceite");
    verificar(fabrica.linhas() == 2 && fabrica.colunas() == 5 &&
              fabrica.terreno(Posicao(0, 1)).simbolo() == '#', "Recriacao alterou terreno");
}

static void testarAleatorio() {
    for (unsigned int semente = 0; semente < 40; ++semente) {
        Fabrica fabrica(semente);
        std::string erro;
        verificar(fabrica.criarAleatoria(Settings::fabrica_max_linhas,
                                        Settings::fabrica_max_colunas, erro), "Criacao aleatoria");
        int crateras = 0, ferro = 0, silicio = 0, gelo = 0;
        for (int l = 0; l < fabrica.linhas(); ++l)
            for (int c = 0; c < fabrica.colunas(); ++c) {
                const Terreno& terreno = fabrica.terreno(Posicao(l, c));
                switch (terreno.tipo()) {
                case TipoTerreno::Cratera: ++crateras; break;
                case TipoTerreno::Ferro: ++ferro; break;
                case TipoTerreno::Silicio: ++silicio; break;
                case TipoTerreno::Gelo: ++gelo; break;
                case TipoTerreno::Solo: break;
                }
                if (terreno.deposito())
                    verificar(terreno.quantidade() >= Settings::deposito_quantidade_min &&
                              terreno.quantidade() <= Settings::deposito_quantidade_max,
                              "Quantidade aleatoria invalida");
            }
        verificar(crateras == Settings::fabrica_num_crateras &&
                  ferro == Settings::fabrica_num_depositos_ferro &&
                  silicio == Settings::fabrica_num_depositos_silicio &&
                  gelo == Settings::fabrica_num_depositos_gelo, "Contagens ou sobreposicao");
    }
    Fabrica fabrica(3);
    std::string erro;
    verificar(!fabrica.criarAleatoria(0, 10, erro), "Dimensao zero aceite");
    verificar(!fabrica.criarAleatoria(INT_MAX, 10, erro), "Dimensao extrema aceite");
    verificar(!fabrica.criarAleatoria(1, 1, erro), "Area insuficiente aceite");
    verificar(!fabrica.criada(), "Falha aleatoria deixou fabrica criada");
    verificar(fabrica.criarAleatoria(5, 5, erro), "Area exatamente suficiente rejeitada");
}

static void testarConsultaEInterface() {
    Fabrica fabrica(4);
    std::string erro;
    std::istringstream mapa("3 3\n.#%\n$~.\n...\n");
    verificar(fabrica.carregar(mapa, erro), "Criacao para consulta");
    verificar(Posicao::deTexto("ce").linha() == 2 && Posicao::deTexto("ce").coluna() == 4,
              "Conversao de letras");
    verificar(!Posicao::formatoValido("AA") && !Posicao::formatoValido("a1") &&
              !Posicao::formatoValido("aaa"), "Coordenadas invalidas aceites");
    verificar(fabrica.posicoesNaArea(Posicao(0, 0), 0).size() == 1, "Raio zero");
    verificar(fabrica.posicoesNaArea(Posicao(0, 0), 1).size() == 4, "Recorte do raio no canto");
    verificar(fabrica.posicoesNaArea(Posicao(1, 1), 1).size() == 9, "Raio interior");
    verificar(fabrica.posicoesNaArea(Posicao(0, 0), INT_MAX).size() == 9, "Raio extremo");
    bool rejeitou = false;
    try { fabrica.posicoesNaArea(Posicao(0, 0), -1); }
    catch (const std::invalid_argument&) { rejeitou = true; }
    verificar(rejeitou, "Raio negativo aceite");
    rejeitou = false;
    try { fabrica.terreno(Posicao(25, 25)); }
    catch (const std::out_of_range&) { rejeitou = true; }
    verificar(rejeitou, "Acesso fora dos limites aceite");
    Interface interface;
    std::ostringstream consulta;
    interface.listarTerreno(fabrica, Posicao(0, 2), 0, consulta);
    verificar(consulta.str().find("ac: deposito de ferro (") == 0 &&
              consulta.str().find(" unidades)") != std::string::npos, "Detalhes do deposito");
    std::ostringstream desenho;
    interface.mostrarFabrica(fabrica, desenho);
    verificar(desenho.str().find("| ABC |") != std::string::npos &&
              desenho.str().find("|A #% |") != std::string::npos &&
              desenho.str().find("|B$~. |") == std::string::npos &&
              desenho.str().find("Creditos: " + std::to_string(Settings::fabrica_creditos_iniciais))
                  != std::string::npos, "Representacao e painel");

    Fabrica maxima(5);
    verificar(maxima.criarAleatoria(26, 26, erro), "Fabrica maxima");
    std::ostringstream saida;
    interface.mostrarFabrica(maxima, saida);
    std::istringstream linhas(saida.str());
    std::string linha;
    int total = 0;
    while (std::getline(linhas, linha)) {
        verificar(linha.size() == 66, "Largura maxima do desenho");
        ++total;
    }
    verificar(total == 29 && saida.str().find("ABCDEFGHIJKLMNOPQRSTUVWXYZ") != std::string::npos,
              "Altura maxima ou regua");
}

static void testarAplicacao() {
    Aplicacao aplicacao;
    std::istringstream entrada("3 aa\n1 0 4\n1 99999999999999999 4\n1 12 20 extra\n"
                              "1 2+13\n1 12 20\n1 12 20\n3 aa\n3 aa -1\n3 aa 1.5\n3 zz\n"
                              "3 AA\ncompra p aa d\n0 extra\n0\n1 12 20\n");
    std::ostringstream saida;
    aplicacao.executar(entrada, saida);
    const std::string texto = saida.str();
    verificar(texto.find("cria primeiro") != std::string::npos, "Consulta antes da criacao");
    verificar(texto.find("aa: ") != std::string::npos, "Consulta pelo menu");
    verificar(texto.find("ja foi criada") != std::string::npos, "Recriacao pelo menu");
    verificar(texto.find("opcao desconhecida") != std::string::npos, "Funcionalidade posterior aceite");
    verificar(texto.size() >= 5 && texto.substr(texto.size() - 5) == "Fim.\n", "Saida pelo menu");
    verificar(entrada.peek() == '1', "Processou entrada depois de terminar");
    Aplicacao eof;
    std::istringstream vazia;
    std::ostringstream fim;
    eof.executar(vazia, fim);
    verificar(fim.str().find("Fim.") != std::string::npos, "Saida por EOF");
}

int main() {
    try {
        testarMapas();
        testarAleatorio();
        testarConsultaEInterface();
        testarAplicacao();
        std::cout << "Testes Meta 1: OK\n";
    } catch (const std::exception& erro) {
        std::cerr << erro.what() << '\n';
        return 1;
    }
}
