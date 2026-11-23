#ifndef POO_2627_COMANDO_H
#define POO_2627_COMANDO_H
#include <iostream>
#include <string>
#include "Fabrica.h"
#include "Interface.h"
class Comando {
public:
    virtual ~Comando() = default;
    virtual bool validar(std::istream& parametros) = 0;
    virtual bool executa(Fabrica&, const Interface&, std::ostream&) = 0;
    virtual std::string sintaxe() const = 0;
    virtual std::string ajuda() const = 0;
    virtual bool precisaFabrica() const { return true; }
};
class ComandoFabrica : public Comando {
    int linhas_=0, colunas_=0;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override { return false; }
};
class ComandoCarrega : public Comando {
    std::string ficheiro_;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override { return false; }
};
class ComandoCompra : public Comando {
    char tipo_=0, direcao_=0; Posicao posicao_;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
class ComandoVende : public Comando {
    Posicao posicao_;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
class ComandoRoda : public Comando {
    Posicao posicao_; char direcao_=0;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
class ComandoAvanca : public Comando {
    int numero_=1;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
class ComandoEstado : public Comando {

public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
class ComandoLposicao : public Comando {
    Posicao posicao_; int raio_=0;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
class ComandoMelhora : public Comando {
    Posicao posicao_;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
class ComandoContrata : public Comando {
    std::string nome_;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
class ComandoAtribui : public Comando {
    int id_=0; Posicao posicao_;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
class ComandoDespede : public Comando {
    int id_=0;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
class ComandoGrava : public Comando {
    std::string nome_;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
class ComandoRecupera : public Comando {
    std::string nome_;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
};
class ComandoExecuta : public Comando {
    std::string ficheiro_;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override { return false; }
};
class ComandoAjuda : public Comando {
    std::string comando_;
public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override { return false; }
};
class ComandoFim : public Comando {

public:
    bool validar(std::istream& parametros) override;
    bool executa(Fabrica&, const Interface&, std::ostream&) override;
    std::string sintaxe() const override;
    std::string ajuda() const override;
    bool precisaFabrica() const override { return false; }
};
class Analisador {
public:
    static Comando* criar(const std::string& nome);
    static Comando* analisar(const std::string& linha, std::string& erro);
    static bool executarFluxo(std::istream& entrada, Fabrica& fabrica,
                              const Interface& interface, std::ostream& saida, bool interativo);
};
#endif
