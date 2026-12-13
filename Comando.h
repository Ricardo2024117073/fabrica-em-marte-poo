#ifndef POO_COMANDO_H
#define POO_COMANDO_H
#include <iostream>
#include <string>
#include "Fabrica.h"
#include "Interface.h"

class Comando {
public:
    virtual ~Comando();
    virtual bool validar(std::istream& parametros) = 0;
    virtual bool executa(Fabrica&, const Interface&, std::ostream&) = 0;
    virtual std::string sintaxe() const = 0;
    virtual std::string ajuda() const = 0;
    virtual bool precisaFabrica() const;
};

class ComandoAjuda : public Comando {
    std::string comando_;
    static bool semMais(std::istream& p);
    static bool nomeOpcional(std::istream& p, std::string& nome);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override;
};

class ComandoAtribui : public Comando {
    int id_=0; Posicao posicao_;
    static bool semMais(std::istream& p);
    static bool lerInteiro(std::istream& p, int& valor);
    static bool lerPosicao(std::istream& p, Posicao& posicao);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};

class ComandoAvanca : public Comando {
    int numero_=1;
    static bool semMais(std::istream& p);
    static bool lerInteiro(std::istream& p, int& valor);
    static bool inteiroOpcional(std::istream& p, int& valor, int padrao);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};

class ComandoCarrega : public Comando {
    std::string ficheiro_;
    static bool semMais(std::istream& p);
    static bool lerNome(std::istream& p, std::string& nome);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override;
};

class ComandoCompra : public Comando {
    char tipo_=0, direcao_=0; Posicao posicao_;
    static bool semMais(std::istream& p);
    static bool lerPosicao(std::istream& p, Posicao& posicao);
    static bool lerDirecao(std::istream& p, char& direcao);
    static bool lerTipo(std::istream& p, char& tipo);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};

class ComandoContrata : public Comando {
    std::string nome_;
    static bool semMais(std::istream& p);
    static bool lerNome(std::istream& p, std::string& nome);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};

class ComandoDespede : public Comando {
    int id_=0;
    static bool semMais(std::istream& p);
    static bool lerInteiro(std::istream& p, int& valor);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};

class ComandoEstado : public Comando {

    static bool semMais(std::istream& p);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};

class ComandoExecuta : public Comando {
    std::string ficheiro_;
    static bool semMais(std::istream& p);
    static bool lerNome(std::istream& p, std::string& nome);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override;
};

class ComandoFabrica : public Comando {
    int linhas_=0, colunas_=0;
    static bool semMais(std::istream& p);
    static bool lerInteiro(std::istream& p, int& valor);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override;
};

class ComandoFim : public Comando {

    static bool semMais(std::istream& p);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override;
};

class ComandoGrava : public Comando {
    std::string nome_;
    static bool semMais(std::istream& p);
    static bool lerNome(std::istream& p, std::string& nome);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};

class ComandoLposicao : public Comando {
    Posicao posicao_; int raio_=0;
    static bool semMais(std::istream& p);
    static bool lerInteiro(std::istream& p, int& valor);
    static bool inteiroOpcional(std::istream& p, int& valor, int padrao);
    static bool lerPosicao(std::istream& p, Posicao& posicao);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};

class ComandoMelhora : public Comando {
    Posicao posicao_;
    static bool semMais(std::istream& p);
    static bool lerPosicao(std::istream& p, Posicao& posicao);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};

class ComandoRecupera : public Comando {
    std::string nome_;
    static bool semMais(std::istream& p);
    static bool lerNome(std::istream& p, std::string& nome);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};

class ComandoRoda : public Comando {
    Posicao posicao_; char direcao_=0;
    static bool semMais(std::istream& p);
    static bool lerPosicao(std::istream& p, Posicao& posicao);
    static bool lerDirecao(std::istream& p, char& direcao);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};

class ComandoVende : public Comando {
    Posicao posicao_;
    static bool semMais(std::istream& p);
    static bool lerPosicao(std::istream& p, Posicao& posicao);
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};

class Analisador {
public:
    static Comando* criar(const std::string& nome);
    static Comando* analisar(const std::string& linha, std::string& erro);
    static bool executarFluxo(std::istream& entrada, Fabrica& fabrica,
                              const Interface& interface, std::ostream& saida, bool interativo);
};
#endif
