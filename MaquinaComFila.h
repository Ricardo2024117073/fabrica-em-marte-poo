#ifndef POO_MAQUINA_COM_FILA_H
#define POO_MAQUINA_COM_FILA_H
#include "Maquina.h"
#include "Reserva.h"
#include <vector>

// A frente ocupa item_. So existem reservas quando Settings permite mais de uma unidade.
class MaquinaComFila : public Maquina {
    std::vector<Reserva> reservas_;

  protected:
    using Maquina::Maquina;
    bool cheia(int capacidade) const;
    void guardar(Item *item, long long t);
    void despachar(Fabrica &f, long long t);

  public:
    std::string conteudo() const override;
};
#endif
