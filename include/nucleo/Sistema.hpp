#ifndef NUCLEO_SISTEMA_HPP
#define NUCLEO_SISTEMA_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace nucleo {

struct Registro {
    int id;
    std::string descricao;
    bool ativo;
};

class Sistema {
private:
    std::vector<Registro> registros_;
    int proximoId_;

public:
    Sistema() noexcept;

    // Adiciona um novo registro e retorna o ID gerado
    int adicionar(const std::string& descricao);

    // Altera o status (ativo/inativo) de um registro pelo ID
    void alternarStatus(int id);

    // Remove um registro pelo ID
    void remover(int id);

    // Retorna os registros para exibição (somente leitura)
    const std::vector<Registro>& listar() const noexcept;

    // Exemplo de consulta de regra de negócio
    std::size_t contarAtivos() const noexcept;
};

} // namespace nucleo

#endif // NUCLEO_SISTEMA_HPP