#include "nucleo/Sistema.hpp"

namespace nucleo {

std::string descreverMotivo(MotivoRecusa motivo) {
    switch (motivo) {
        case MotivoRecusa::DescricaoVazia:
            return "Recusado: a descricao nao pode ficar em branco.";
        case MotivoRecusa::DescricaoMuitoCurta:
            return "Recusado: digite pelo menos 3 caracteres.";
        case MotivoRecusa::DescricaoDuplicada:
            return "Recusado: ja existe um registro com essa descricao.";
    }
    return "Motivo de recusa desconhecido.";
}

Sistema::Sistema() noexcept : proximoId_(1) {}

ResultadoAdicao Sistema::adicionar(const std::string& descricao) {
    if (descricao.empty()) {
        return MotivoRecusa::DescricaoVazia;
    }
    if (descricao.size() < 3) {
        return MotivoRecusa::DescricaoMuitoCurta;
    }

    const Registro* existente = registros_.buscarSe(
        [&descricao](const Registro& r) { return r.descricao == descricao; });
    if (existente != nullptr) {
        return MotivoRecusa::DescricaoDuplicada;
    }

    if (registros_.tamanho() >= LIMITE_MAXIMO) {
        throw ErroCapacidadeMaxima(LIMITE_MAXIMO);
    }

    int idGerado = proximoId_++;
    registros_.adicionar(Registro{idGerado, descricao, true});
    return idGerado;
}

void Sistema::alternarStatus(int id) {
    Registro* reg = registros_.buscarSe([id](const Registro& r) { return r.id == id; });
    if (reg == nullptr) {
        throw ErroIdInexistente(id);
    }
    reg->ativo = !reg->ativo;
}

void Sistema::remover(int id) {
    bool removido = registros_.removerSe([id](const Registro& r) { return r.id == id; });
    if (!removido) {
        throw ErroIdInexistente(id);
    }
}

const std::vector<Registro>& Sistema::listar() const noexcept {
    return registros_.todos();
}

std::size_t Sistema::contarAtivos() const noexcept {
    std::size_t total = 0;
    for (const auto& reg : registros_.todos()) {
        if (reg.ativo) {
            ++total;
        }
    }
    return total;
}

} // namespace nucleo