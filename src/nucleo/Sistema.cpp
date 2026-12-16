#include "nucleo/Sistema.hpp"
#include <algorithm>
#include <stdexcept>

namespace nucleo {

Sistema::Sistema() noexcept : proximoId_(1) {}

int Sistema::adicionar(const std::string& descricao) {
    if (descricao.empty()) {
        throw std::invalid_argument("A descricao nao pode ser vazia.");
    }

    Registro novo{proximoId_, descricao, true};
    registros_.push_back(std::move(novo));
    return proximoId_++;
}

void Sistema::alternarStatus(int id) {
    for (auto& reg : registros_) {
        if (reg.id == id) {
            reg.ativo = !reg.ativo;
            return;
        }
    }
    throw std::runtime_error("Registro nao encontrado com o ID informado.");
}

void Sistema::remover(int id) {
    auto it = std::remove_if(registros_.begin(), registros_.end(),
        [id](const Registro& reg) {
            return reg.id == id;
        });

    if (it == registros_.end()) {
        throw std::runtime_error("Impossivel remover: ID nao encontrado.");
    }

    registros_.erase(it, registros_.end());
}

const std::vector<Registro>& Sistema::listar() const noexcept {
    return registros_;
}

std::size_t Sistema::contarAtivos() const noexcept {
    std::size_t total = 0;
    for (const auto& reg : registros_) {
        if (reg.ativo) {
            ++total;
        }
    }
    return total;
}

} // namespace nucleo