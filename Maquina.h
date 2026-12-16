#ifndef POO_MAQUINA_H
#define POO_MAQUINA_H
#include "Item.h"
#include "Posicao.h"
#include <set>
class Fabrica;
class Maquina {
  private:
    Posicao posicao_;
    char direcao_;
    std::set<int> equipa_;
    int melhorias_ = 0;
    Item *item_ = nullptr;
    long long entrada_ = -1;

  protected:
    Maquina(const Maquina &outra);
    Maquina &operator=(const Maquina &outra);
    int getMelhorias() const;
    const Item *getItem() const;
    long long getEntrada() const;
    void substituirItem(Item *novo, long long instante);
    void registarEntrada(long long instante);
    int duracao(int base) const;
    bool entregar(Fabrica &fabrica, long long instante);

  public:
    Maquina(const Posicao &posicao, char direcao);
    virtual ~Maquina();
    virtual int custoMelhoria() const { return -1; }
    void melhorar() {
        if (custoMelhoria() >= 0)
            ++melhorias_;
    }
    void associar(int id) { equipa_.insert(id); }
    void retirar(int id) { equipa_.erase(id); }
    void libertarEquipa() { equipa_.clear(); }
    bool tem(int id) const { return equipa_.count(id) != 0; }

    Posicao posicao() const;
    char direcao() const;
    void rodar(char direcao);
    static bool direcaoValida(char direcao);
    static bool tipoValido(char tipo);
    static int custoTipo(char tipo);
    virtual Maquina *clone() const = 0;
    virtual char tipo() const = 0;
    virtual std::string nome() const = 0;
    virtual char simbolo() const;
    virtual bool receber(Item *item, long long instante);
    virtual void atuar(Fabrica &fabrica, long long instante) = 0;
    virtual std::string conteudo() const;
    virtual std::string configuracao() const;
    std::string descricao() const;
};
#endif
