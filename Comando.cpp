#include "Comando.h"
#include "Settings.h"
#include <fstream>
#include <sstream>

Comando::~Comando() = default;
bool Comando::precisaFabrica() const { return true; }

bool ComandoAjuda::validar(std::istream& p) {
    if (!nomeOpcional(p,comando_) || !semMais(p)) return false;
    if (comando_.empty()) return true;
    Comando* comando=Analisador::criar(comando_);
    const bool conhecido=comando!=nullptr;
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

bool ComandoAjuda::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    const char* nomesComandos[] = {"fabrica","carrega","compra","vende","roda","avanca","estado","lposicao","melhora","contrata","atribui","despede","grava","recupera","executa","ajuda","fim"};
    (void)f; (void)i;
    if (!comando_.empty()) {
        Comando* c=Analisador::criar(comando_);
        if (!c) s << "Erro: comando desconhecido.\n";
        else { s << c->ajuda() << '\n'; delete c; }
    } else {
        for (const char* nome : nomesComandos) {
            Comando* c=Analisador::criar(nome);
            s << c->sintaxe() << '\n'; delete c;
        }
    }
    return true;
}

bool ComandoAjuda::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoAjuda::nomeOpcional(std::istream& p, std::string& nome) {
    p>>std::ws; nome.clear();
    if (p.eof()) return true;
    return static_cast<bool>(p>>nome);
}
bool ComandoAjuda::precisaFabrica() const { return false; }

bool ComandoAtribui::validar(std::istream& p) { return lerInteiro(p,id_) && id_>0 && lerPosicao(p,posicao_) && semMais(p); }

std::string ComandoAtribui::sintaxe() const { return "atribui <id> <lc>"; }

std::string ComandoAtribui::ajuda() const {
    return sintaxe() +
        "\nid: inteiro positivo do engenheiro."
        "\nlc: duas letras da maquina."
        "\nPrevisto: muda a associacao do engenheiro."
        "\nFalha: sem fabrica, engenheiro ou maquina."
        "\nExemplo: atribui 2 ab.";
}

bool ComandoAtribui::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    (void)i; if (!f.maquina(posicao_)) s << "Erro: nao existe maquina nessa posicao.\n"; else s << "atribui: execucao prevista para a entrega final.\n"; return true;
}

bool ComandoAtribui::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoAtribui::lerInteiro(std::istream& p, int& valor) {
    std::string texto; if (!(p>>texto)) return false;
    std::istringstream numero(texto); char extra;
    return (numero>>valor) && !(numero>>extra);
}

bool ComandoAtribui::lerPosicao(std::istream& p, Posicao& posicao) {
    std::string texto;
    if (!(p>>texto) || !Posicao::formatoValido(texto)) return false;
    posicao=Posicao::deTexto(texto); return true;
}

bool ComandoAvanca::validar(std::istream& p) { return inteiroOpcional(p,numero_,1) && numero_>0 && semMais(p); }

std::string ComandoAvanca::sintaxe() const { return "avanca [n]"; }

std::string ComandoAvanca::ajuda() const {
    return sintaxe() +
        "\nn: inteiro positivo, por omissao 1."
        "\nAvanca um instante de cada vez, chama as maquinas e apresenta o ecra em cada passo."
        "\nFalha: sem fabrica, com n invalido ou se o contador esgotar."
        "\nExemplo: avanca 10.";
}

bool ComandoAvanca::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    for (int n=0; n<numero_; ++n) { std::string erro; if (!f.avancar(erro)) { s << "Erro: " << erro << '\n'; break; } i.mostrarFabrica(f,s); } return true;
}

bool ComandoAvanca::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoAvanca::lerInteiro(std::istream& p, int& valor) {
    std::string texto; if (!(p>>texto)) return false;
    std::istringstream numero(texto); char extra;
    return (numero>>valor) && !(numero>>extra);
}

bool ComandoAvanca::inteiroOpcional(std::istream& p, int& valor, int padrao) {
    p>>std::ws;
    if (p.eof()) { valor=padrao; return true; }
    return lerInteiro(p,valor);
}

bool ComandoCarrega::validar(std::istream& p) { return lerNome(p,ficheiro_) && semMais(p); }

std::string ComandoCarrega::sintaxe() const { return "carrega <ficheiro>"; }

std::string ComandoCarrega::ajuda() const {
    return sintaxe() +
        "\nficheiro: caminho do mapa (entre aspas se tiver espacos)."
        "\nCria a fabrica do mapa."
        "\nFalha: se ja existe fabrica, o ficheiro nao abre ou o formato e invalido."
        "\nExemplo: carrega mapa.txt.";
}

bool ComandoCarrega::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    std::string erro; if (f.carregarFicheiro(ficheiro_,erro)) i.mostrarFabrica(f,s); else s << "Erro: " << erro << '\n'; return true;
}

bool ComandoCarrega::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoCarrega::lerNome(std::istream& p, std::string& nome) {
    p>>std::ws;
    if (p.peek()=='"') {
        p.get();
        if (!std::getline(p,nome,'"') || p.eof()) return false;
    } else if (!(p>>nome)) return false;
    return nome.find_first_not_of(" \t\r\n")!=std::string::npos;
}
bool ComandoCarrega::precisaFabrica() const { return false; }

bool ComandoCompra::validar(std::istream& p) { return lerTipo(p,tipo_) && lerPosicao(p,posicao_) && lerDirecao(p,direcao_) && semMais(p); }

std::string ComandoCompra::sintaxe() const { return "compra <tipo> <lc> <dir>"; }

std::string ComandoCompra::ajuda() const {
    return sintaxe() +
        "\ntipo: p perfuradora, t transportador, r refinaria, o oficina, s silo, l lancador."
        "\nlc: duas letras da posicao."
        "\ndir: c, b, e ou d."
        "\nCompra - Falha: sem fabrica, sem creditos, fora da area, numa cratera ou numa posicao ocupada."
        "\nExemplo: compra s ab d.";
}

bool ComandoCompra::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    std::string erro; if (f.comprar(tipo_,posicao_,direcao_,erro)) i.mostrarFabrica(f,s); else s << "Erro: " << erro << '\n'; return true;
}

bool ComandoCompra::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoCompra::lerPosicao(std::istream& p, Posicao& posicao) {
    std::string texto;
    if (!(p>>texto) || !Posicao::formatoValido(texto)) return false;
    posicao=Posicao::deTexto(texto); return true;
}

bool ComandoCompra::lerDirecao(std::istream& p, char& direcao) {
    std::string texto;
    if (!(p>>texto) || texto.size()!=1 || !Maquina::direcaoValida(texto[0])) return false;
    direcao=texto[0]; return true;
}

bool ComandoCompra::lerTipo(std::istream& p, char& tipo) {
    std::string texto;
    if (!(p>>texto) || texto.size()!=1 || !Maquina::tipoValido(texto[0])) return false;
    tipo=texto[0]; return true;
}

bool ComandoContrata::validar(std::istream& p) { return lerNome(p,nome_) && semMais(p); }

std::string ComandoContrata::sintaxe() const { return "contrata <nome>"; }

std::string ComandoContrata::ajuda() const {
    return sintaxe() +
        "\nnome: nome do engenheiro; pode repetir-se."
        "\nPrevisto: contrata, paga o custo e atribui ID unico."
        "\nFalha: sem fabrica, nome ou creditos."
        "\nExemplo: contrata joaquim.";
}

bool ComandoContrata::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    (void)f; (void)i; s << "contrata: execucao prevista para a entrega final.\n"; return true;
}

bool ComandoContrata::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoContrata::lerNome(std::istream& p, std::string& nome) {
    p>>std::ws;
    if (p.peek()=='"') {
        p.get();
        if (!std::getline(p,nome,'"') || p.eof()) return false;
    } else if (!(p>>nome)) return false;
    return nome.find_first_not_of(" \t\r\n")!=std::string::npos;
}

bool ComandoDespede::validar(std::istream& p) { return lerInteiro(p,id_) && id_>0 && semMais(p); }

std::string ComandoDespede::sintaxe() const { return "despede <id>"; }

std::string ComandoDespede::ajuda() const {
    return sintaxe() +
        "\nid: inteiro positivo do engenheiro."
        "\nPrevisto: remove o engenheiro e o seu salario."
        "\nFalha: sem fabrica ou ID existente."
        "\nExemplo: despede 2.";
}

bool ComandoDespede::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    (void)f; (void)i; s << "despede: execucao prevista para a entrega final.\n"; return true;
}

bool ComandoDespede::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoDespede::lerInteiro(std::istream& p, int& valor) {
    std::string texto; if (!(p>>texto)) return false;
    std::istringstream numero(texto); char extra;
    return (numero>>valor) && !(numero>>extra);
}

bool ComandoEstado::validar(std::istream& p) { return semMais(p); }

std::string ComandoEstado::sintaxe() const { return "estado"; }

std::string ComandoEstado::ajuda() const {
    return sintaxe() +
        "\nSem parametros."
        "\nLista instante, creditos, maquinas, conteudo, configuracao, engenheiros e totais enviados."
        "\nFalha: se a fabrica ainda nao foi criada."
        "\nExemplo: estado.";
}

bool ComandoEstado::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    (void)i; f.estado(s); return true;
}

bool ComandoEstado::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoExecuta::validar(std::istream& p) { return lerNome(p,ficheiro_) && semMais(p); }

std::string ComandoExecuta::sintaxe() const { return "executa <ficheiro>"; }

std::string ComandoExecuta::ajuda() const {
    return sintaxe() +
        "\nficheiro: caminho de um ficheiro de comandos, uma linha por comando; aspas para caminhos com espacos."
        "\nUsa o mesmo processamento do teclado."
        "\nFalha: se nao abre ou excede 16 ficheiros encadeados."
        "\nfim termina toda a sessao."
        "\nExemplo: executa teste.txt.";
}

bool ComandoExecuta::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    std::ifstream entrada(ficheiro_);
    if (!entrada) { s << "Erro: nao foi possivel abrir o ficheiro de comandos: " << ficheiro_ << '\n'; return true; }
    static int profundidade=0;
    if (profundidade>=16) { s << "Erro: limite de ficheiros de comandos encadeados atingido.\n"; return true; }
    ++profundidade;
    const bool continuar=Analisador::executarFluxo(entrada,f,i,s,false);
    --profundidade;
    return continuar;
}

bool ComandoExecuta::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoExecuta::lerNome(std::istream& p, std::string& nome) {
    p>>std::ws;
    if (p.peek()=='"') {
        p.get();
        if (!std::getline(p,nome,'"') || p.eof()) return false;
    } else if (!(p>>nome)) return false;
    return nome.find_first_not_of(" \t\r\n")!=std::string::npos;
}
bool ComandoExecuta::precisaFabrica() const { return false; }

bool ComandoFabrica::validar(std::istream& p) { return lerInteiro(p,linhas_) && lerInteiro(p,colunas_) && linhas_>0 && colunas_>0 && linhas_<=Settings::fabrica_max_linhas && colunas_<=Settings::fabrica_max_colunas && linhas_<=26 && colunas_<=26 && semMais(p); }

std::string ComandoFabrica::sintaxe() const { return "fabrica <nl> <nc>"; }

std::string ComandoFabrica::ajuda() const {
    return sintaxe() +
        "\nnl: numero de linhas, inteiro positivo ate ao limite de Settings (maximo 26)."
        "\nnc: numero de colunas, inteiro positivo ate ao limite de Settings (maximo 26)."
        "\nCria terreno aleatorio."
        "\nFalha se ja existe fabrica ou nao cabem as crateras e depositos."
        "\nExemplo: fabrica 12 20.";
}

bool ComandoFabrica::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    std::string erro; if (f.criarAleatoria(linhas_,colunas_,erro)) i.mostrarFabrica(f,s); else s << "Erro: " << erro << '\n'; return true;
}

bool ComandoFabrica::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoFabrica::lerInteiro(std::istream& p, int& valor) {
    std::string texto; if (!(p>>texto)) return false;
    std::istringstream numero(texto); char extra;
    return (numero>>valor) && !(numero>>extra);
}
bool ComandoFabrica::precisaFabrica() const { return false; }

bool ComandoFim::validar(std::istream& p) { return semMais(p); }

std::string ComandoFim::sintaxe() const { return "fim"; }

std::string ComandoFim::ajuda() const {
    return sintaxe() +
        "\nSem parametros."
        "\nTermina a sessao, incluindo ficheiros executa encadeados."
        "\nOs destrutores libertam maquinas, itens, filas e arrays."
        "\nFalha: se forem escritos parametros adicionais."
        "\nExemplo: fim.";
}

bool ComandoFim::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    (void)f; (void)i; s << "Fim.\n"; return false;
}

bool ComandoFim::semMais(std::istream& p) { std::string extra; return !(p>>extra); }
bool ComandoFim::precisaFabrica() const { return false; }

bool ComandoGrava::validar(std::istream& p) { return lerNome(p,nome_) && semMais(p); }

std::string ComandoGrava::sintaxe() const { return "grava <nome>"; }

std::string ComandoGrava::ajuda() const {
    return sintaxe() +
        "\nnome: identificador da copia."
        "\nPrevisto: guarda em memoria todo o estado, sem associacoes engenheiro-maquina; substitui uma copia com o mesmo nome."
        "\nFalha: sem fabrica ou nome."
        "\nExemplo: grava antes.";
}

bool ComandoGrava::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    (void)f; (void)i; s << "grava: execucao prevista para a entrega final.\n"; return true;
}

bool ComandoGrava::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoGrava::lerNome(std::istream& p, std::string& nome) {
    p>>std::ws;
    if (p.peek()=='"') {
        p.get();
        if (!std::getline(p,nome,'"') || p.eof()) return false;
    } else if (!(p>>nome)) return false;
    return nome.find_first_not_of(" \t\r\n")!=std::string::npos;
}

bool ComandoLposicao::validar(std::istream& p) { return lerPosicao(p,posicao_) && inteiroOpcional(p,raio_,0) && raio_>=0 && semMais(p); }

std::string ComandoLposicao::sintaxe() const { return "lposicao <lc> [n]"; }

std::string ComandoLposicao::ajuda() const {
    return sintaxe() +
        "\nlc: duas letras minusculas."
        "\nn: raio inteiro nao negativo, por omissao zero."
        "\nConsulta terreno, deposito e maquina no quadrado recortado aos limites."
        "\nFalha: sem fabrica ou se o centro esta fora dela."
        "\nExemplo: lposicao df 2.";
}

bool ComandoLposicao::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    i.listarTerreno(f,posicao_,raio_,s); return true;
}

bool ComandoLposicao::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoLposicao::lerInteiro(std::istream& p, int& valor) {
    std::string texto; if (!(p>>texto)) return false;
    std::istringstream numero(texto); char extra;
    return (numero>>valor) && !(numero>>extra);
}

bool ComandoLposicao::inteiroOpcional(std::istream& p, int& valor, int padrao) {
    p>>std::ws;
    if (p.eof()) { valor=padrao; return true; }
    return lerInteiro(p,valor);
}

bool ComandoLposicao::lerPosicao(std::istream& p, Posicao& posicao) {
    std::string texto;
    if (!(p>>texto) || !Posicao::formatoValido(texto)) return false;
    posicao=Posicao::deTexto(texto); return true;
}

bool ComandoMelhora::validar(std::istream& p) { return lerPosicao(p,posicao_) && semMais(p); }

std::string ComandoMelhora::sintaxe() const { return "melhora <lc>"; }

std::string ComandoMelhora::ajuda() const {
    return sintaxe() +
        "\nlc: duas letras da posicao."
        "\nPrevisto: melhora uma maquina, pagando o custo de Settings; nao altera maquinas sem melhoria."
        "\nPode falhar sem fabrica, maquina ou creditos."
        "\nExemplo: melhora ab.";
}

bool ComandoMelhora::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    (void)i; if (!f.maquina(posicao_)) s << "Erro: nao existe maquina nessa posicao.\n"; else s << "melhora: execucao prevista para a entrega final.\n"; return true;
}

bool ComandoMelhora::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoMelhora::lerPosicao(std::istream& p, Posicao& posicao) {
    std::string texto;
    if (!(p>>texto) || !Posicao::formatoValido(texto)) return false;
    posicao=Posicao::deTexto(texto); return true;
}

bool ComandoRecupera::validar(std::istream& p) { return lerNome(p,nome_) && semMais(p); }

std::string ComandoRecupera::sintaxe() const { return "recupera <nome>"; }

std::string ComandoRecupera::ajuda() const {
    return sintaxe() +
        "\nnome: identificador da copia."
        "\nPrevisto: recupera o estado guardado, com engenheiros livres, sem eliminar a copia."
        "\nFalha: sem fabrica ou copia existente."
        "\nExemplo: recupera antes.";
}

bool ComandoRecupera::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    (void)f; (void)i; s << "recupera: execucao prevista para a entrega final.\n"; return true;
}

bool ComandoRecupera::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoRecupera::lerNome(std::istream& p, std::string& nome) {
    p>>std::ws;
    if (p.peek()=='"') {
        p.get();
        if (!std::getline(p,nome,'"') || p.eof()) return false;
    } else if (!(p>>nome)) return false;
    return nome.find_first_not_of(" \t\r\n")!=std::string::npos;
}

bool ComandoRoda::validar(std::istream& p) { return lerPosicao(p,posicao_) && lerDirecao(p,direcao_) && semMais(p); }

std::string ComandoRoda::sintaxe() const { return "roda <lc> <dir>"; }

std::string ComandoRoda::ajuda() const {
    return sintaxe() +
        "\nlc: duas letras da posicao."
        "\ndir: c cima, b baixo, e esquerda, d direita."
        "\nAltera a saida."
        "\nFalha: sem fabrica, sem maquina ou com direcao invalida."
        "\nExemplo: roda ab b.";
}

bool ComandoRoda::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    std::string erro; if (f.rodar(posicao_,direcao_,erro)) i.mostrarFabrica(f,s); else s << "Erro: " << erro << '\n'; return true;
}

bool ComandoRoda::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoRoda::lerPosicao(std::istream& p, Posicao& posicao) {
    std::string texto;
    if (!(p>>texto) || !Posicao::formatoValido(texto)) return false;
    posicao=Posicao::deTexto(texto); return true;
}

bool ComandoRoda::lerDirecao(std::istream& p, char& direcao) {
    std::string texto;
    if (!(p>>texto) || texto.size()!=1 || !Maquina::direcaoValida(texto[0])) return false;
    direcao=texto[0]; return true;
}

bool ComandoVende::validar(std::istream& p) { return lerPosicao(p,posicao_) && semMais(p); }

std::string ComandoVende::sintaxe() const { return "vende <lc>"; }

std::string ComandoVende::ajuda() const {
    return sintaxe() +
        "\nlc: duas letras da posicao."
        "\nVende a maquina e elimina os seus itens; devolve a percentagem do custo indicada em Settings."
        "\nFalha: sem fabrica ou sem maquina na posicao."
        "\nExemplo: vende ab.";
}

bool ComandoVende::executa(Fabrica& f, const Interface& i, std::ostream& s) {
    std::string erro; if (f.vender(posicao_,erro)) i.mostrarFabrica(f,s); else s << "Erro: " << erro << '\n'; return true;
}

bool ComandoVende::semMais(std::istream& p) { std::string extra; return !(p>>extra); }

bool ComandoVende::lerPosicao(std::istream& p, Posicao& posicao) {
    std::string texto;
    if (!(p>>texto) || !Posicao::formatoValido(texto)) return false;
    posicao=Posicao::deTexto(texto); return true;
}

Comando* Analisador::criar(const std::string& nome) {
    if (nome=="fabrica") return new ComandoFabrica();
    if (nome=="carrega") return new ComandoCarrega();
    if (nome=="compra") return new ComandoCompra();
    if (nome=="vende") return new ComandoVende();
    if (nome=="roda") return new ComandoRoda();
    if (nome=="avanca") return new ComandoAvanca();
    if (nome=="estado") return new ComandoEstado();
    if (nome=="lposicao") return new ComandoLposicao();
    if (nome=="melhora") return new ComandoMelhora();
    if (nome=="contrata") return new ComandoContrata();
    if (nome=="atribui") return new ComandoAtribui();
    if (nome=="despede") return new ComandoDespede();
    if (nome=="grava") return new ComandoGrava();
    if (nome=="recupera") return new ComandoRecupera();
    if (nome=="executa") return new ComandoExecuta();
    if (nome=="ajuda") return new ComandoAjuda();
    if (nome=="fim") return new ComandoFim();
    return nullptr;
}

Comando* Analisador::analisar(const std::string& linha, std::string& erro) {
    erro.clear();
    std::istringstream parametros(linha);
    std::string nome;
    if (!(parametros>>nome)) return nullptr;
    Comando* comando=criar(nome);
    if (!comando) { erro="Comando desconhecido. Usa ajuda."; return nullptr; }
    if (!comando->validar(parametros)) {
        erro="Parametros invalidos. Usa "+comando->sintaxe()+". Consulta ajuda "+nome+".";
        delete comando; return nullptr;
    }
    return comando;
}

bool Analisador::executarFluxo(std::istream& entrada, Fabrica& fabrica,
                               const Interface& interface, std::ostream& saida, bool interativo) {
    std::string linha;
    bool primeira=true;
    while (true) {
        if (interativo) saida << "> ";
        if (!std::getline(entrada,linha)) break;
        if (primeira && linha.size()>=3 && static_cast<unsigned char>(linha[0])==0xEF &&
            static_cast<unsigned char>(linha[1])==0xBB && static_cast<unsigned char>(linha[2])==0xBF)
            linha.erase(0,3);
        primeira=false;
        std::string erro;
        Comando* cmd=analisar(linha,erro);
        if (!cmd) { if (!erro.empty()) saida << "Erro: " << erro << '\n'; continue; }
        bool continuar=true;
        if (cmd->precisaFabrica() && !fabrica.criada()) saida << "Erro: cria primeiro a fabrica.\n";
        else continuar=cmd->executa(fabrica,interface,saida);
        delete cmd;
        if (!continuar) return false;
    }
    if (entrada.bad()) saida << "Erro: falha ao ler o fluxo de comandos.\n";
    return true;
}
