#include "MaquinaComFila.h"

bool MaquinaComFila::cheia(int capacidade) const {
    return static_cast<int>(reservas_.size()) + (getItem() ? 1 : 0) >= capacidade;
}
void MaquinaComFila::guardar(Item *item, long long t) {
    if (getItem())
        reservas_.emplace_back(item, t);
    else {
        substituirItem(item, t);
    }
}
void MaquinaComFila::despachar(Fabrica &f, long long t) {
    if (!entregar(f, t) || reservas_.empty())
        return;
    const long long entrada = reservas_.front().entrada();
    substituirItem(reservas_.front().retirar(), entrada);
    reservas_.erase(reservas_.begin());
}

std::string MaquinaComFila::conteudo() const {
    auto texto = Maquina::conteudo();
    for (const auto &r : reservas_)
        texto += ", " + r.nome();
    return texto;
}
