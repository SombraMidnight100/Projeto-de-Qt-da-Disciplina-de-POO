#ifndef NUCLEO_ITEM_HPP
#define NUCLEO_ITEM_HPP

#include <string>

namespace nucleo {

class Item {
private:
    int id_;
    std::string titulo_;
    bool concluido_;

public:
    Item(int id, const std::string& titulo);

    int getId() const noexcept;
    const std::string& getTitulo() const noexcept;
    bool isConcluido() const noexcept;

    void setTitulo(const std::string& novoTitulo);
    void marcarConcluido(bool status) noexcept;
};

} // namespace nucleo

#endif // NUCLEO_ITEM_HPP