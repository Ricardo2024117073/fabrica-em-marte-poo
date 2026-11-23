#ifndef POO_MAQUINA_H
#define POO_MAQUINA_H
#include "Posicao.h"
#include "Item.h"
class Fabrica;
class Maquina {
    Posicao posicao_;
    char direcao_;
protected:
    Maquina(const Maquina& outra);
    Maquina& operator=(const Maquina& outra);
    Item* item_ = nullptr;
    long long entrada_ = -1;
    bool entregar(Fabrica& fabrica, long long instante);
public:
    Maquina(const Posicao& posicao, char direcao);
    virtual ~Maquina();

    Posicao posicao() const;
    char direcao() const;
    void rodar(char direcao);
    static bool direcaoValida(char direcao);
    static bool tipoValido(char tipo);
    static int custoTipo(char tipo);
    virtual Maquina* clone() const = 0;
    virtual char tipo() const = 0;
    virtual std::string nome() const = 0;
    virtual char simbolo() const;
    virtual bool receber(Item* item, long long instante);
    virtual void atuar(Fabrica& fabrica, long long instante) = 0;
    virtual std::string conteudo() const;
    virtual std::string configuracao() const;
    std::string descricao() const;
};
class Perfuradora : public Maquina {
    int progresso_ = 0;
public:
    Perfuradora(const Posicao& posicao, char direcao);
    Maquina* clone() const override;
    char tipo() const override;
    std::string nome() const override;
    void atuar(Fabrica& fabrica, long long instante) override;
    std::string configuracao() const override;
};
class Transportador : public Maquina {
public:
    Transportador(const Posicao& posicao, char direcao);
    Maquina* clone() const override;
    char tipo() const override;
    std::string nome() const override;
    char simbolo() const override;
    bool receber(Item* item, long long instante) override;
    void atuar(Fabrica& fabrica, long long instante) override;
};
// Os ciclos de transformacao e lancamento ficam para a entrega final.
class Refinaria : public Maquina {
public:
    Refinaria(const Posicao& posicao, char direcao);
    Maquina* clone() const override;
    char tipo() const override;
    std::string nome() const override;
    void atuar(Fabrica&, long long) override;
    std::string configuracao() const override;
};
class Oficina : public Maquina {
public:
    Oficina(const Posicao& posicao, char direcao);
    Maquina* clone() const override;
    char tipo() const override;
    std::string nome() const override;
    void atuar(Fabrica&, long long) override;
    std::string configuracao() const override;
};
class Lancador : public Maquina {
public:
    Lancador(const Posicao& posicao, char direcao);
    Maquina* clone() const override;
    char tipo() const override;
    std::string nome() const override;
    void atuar(Fabrica&, long long) override;
    std::string configuracao() const override;
};
#endif
