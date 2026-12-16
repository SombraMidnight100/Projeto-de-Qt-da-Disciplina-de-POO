#ifndef NUCLEO_SISTEMA_HPP
#define NUCLEO_SISTEMA_HPP

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

namespace nucleo {

// ============================================================================
// C1: Template de coleção genérica do domínio
// ============================================================================
template <typename T>
class Colecao {
private:
    std::vector<T> itens_;

public:
    void adicionar(T item) {
        itens_.push_back(std::move(item));
    }

    template <typename Predicado>
    bool removerSe(Predicado pred) {
        auto it = std::remove_if(itens_.begin(), itens_.end(), pred);
        if (it == itens_.end()) {
            return false;
        }
        itens_.erase(it, itens_.end());
        return true;
    }

    template <typename Predicado>
    T* buscarSe(Predicado pred) {
        for (auto& item : itens_) {
            if (pred(item)) {
                return &item;
            }
        }
        return nullptr;
    }

    const std::vector<T>& todos() const noexcept {
        return itens_;
    }

    std::size_t tamanho() const noexcept {
        return itens_.size();
    }
};

// ============================================================================
// C3: Hierarquia de exceções do domínio (com dados estruturados nas folhas)
// ============================================================================
class ErroDominio : public std::runtime_error {
public:
    explicit ErroDominio(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

class ErroIdInexistente : public ErroDominio {
private:
    int idBuscado_;

public:
    explicit ErroIdInexistente(int id)
        : ErroDominio("Registro nao encontrado com o ID informado."),
          idBuscado_(id) {}

    int getIdBuscado() const noexcept { return idBuscado_; }
};

class ErroCapacidadeMaxima : public ErroDominio {
private:
    std::size_t limite_;

public:
    explicit ErroCapacidadeMaxima(std::size_t limite)
        : ErroDominio("Capacidade maxima de registros atingida."),
          limite_(limite) {}

    std::size_t getLimite() const noexcept { return limite_; }
};

// ============================================================================
// C4: Interface pura de domínio (implementada pelo Terminal e pela Janela Qt)
// ============================================================================
class ObservadorEstado {
public:
    virtual ~ObservadorEstado() = default;
    virtual void atualizarVisao() = 0;
};

// ============================================================================
// Entidade e C2: std::variant com motivo de recusa + tradução única no núcleo
// ============================================================================
struct Registro {
    int id;
    std::string descricao;
    bool ativo;
};

enum class MotivoRecusa {
    DescricaoVazia,
    DescricaoMuitoCurta,
    DescricaoDuplicada
};

using ResultadoAdicao = std::variant<int, MotivoRecusa>;

// Função única no núcleo: usada tanto pelo Terminal quanto pela Janela Qt
std::string descreverMotivo(MotivoRecusa motivo);

class Sistema {
private:
    Colecao<Registro> registros_; // C1
    int proximoId_;
    static constexpr std::size_t LIMITE_MAXIMO = 50;

public:
    Sistema() noexcept;

    ResultadoAdicao adicionar(const std::string& descricao); // C2 e C3
    void alternarStatus(int id);                             // C3
    void remover(int id);                                    // C3

    const std::vector<Registro>& listar() const noexcept;
    std::size_t contarAtivos() const noexcept;
};

} // namespace nucleo

#endif // NUCLEO_SISTEMA_HPP