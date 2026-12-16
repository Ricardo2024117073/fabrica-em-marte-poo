#ifndef POO_2627_POSICAO_H
#define POO_2627_POSICAO_H

#include <string>

class Posicao {
  public:
    Posicao(int linha = 0, int coluna = 0);
    bool valida() const;
    int linha() const;
    int coluna() const;
    std::string texto() const;
    static bool formatoValido(const std::string &texto);
    static Posicao deTexto(const std::string &texto);

  private:
    int linha_;
    int coluna_;
};

#endif
