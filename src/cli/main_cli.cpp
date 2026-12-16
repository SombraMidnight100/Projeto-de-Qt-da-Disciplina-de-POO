#include "nucleo/Sistema.hpp"
#include <iostream>
#include <limits>
#include <string>
#include <variant>

class FrontEndTerminal : public nucleo::ObservadorEstado {
private:
    nucleo::Sistema sistema_;

public:
    void atualizarVisao() override {
        const auto& lista = sistema_.listar();
        std::cout << "\n--- Registros (" << sistema_.contarAtivos() << " ativos) ---\n";
        for (const auto& reg : lista) {
            std::cout << "[" << reg.id << "] "
                      << (reg.ativo ? "(Ativo)   " : "(Inativo) ")
                      << reg.descricao << "\n";
        }
    }

    void executar() {
        int opcao = -1;
        while (opcao != 0) {
            std::cout << "\n1. Adicionar | 2. Listar | 3. Alternar Status | 4. Remover | 0. Sair\nEscolha: ";
            if (!(std::cin >> opcao)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            try {
                if (opcao == 1) {
                    std::cout << "Descricao: ";
                    std::string desc;
                    std::getline(std::cin, desc);

                    nucleo::ResultadoAdicao resultado = sistema_.adicionar(desc);
                    if (std::holds_alternative<nucleo::MotivoRecusa>(resultado)) {
                        // C2: Chama a mesma função de tradução do núcleo usada na GUI
                        auto motivo = std::get<nucleo::MotivoRecusa>(resultado);
                        std::cout << nucleo::descreverMotivo(motivo) << "\n";
                    } else {
                        std::cout << "Adicionado com ID " << std::get<int>(resultado) << ".\n";
                        atualizarVisao();
                    }
                } else if (opcao == 2) {
                    atualizarVisao();
                } else if (opcao == 3) {
                    std::cout << "ID para alternar: ";
                    int id = 0;
                    std::cin >> id;
                    sistema_.alternarStatus(id);
                    atualizarVisao();
                } else if (opcao == 4) {
                    std::cout << "ID para remover: ";
                    int id = 0;
                    std::cin >> id;
                    sistema_.remover(id);
                    atualizarVisao();
                }
            } catch (const nucleo::ErroIdInexistente& e) {
                std::cerr << "Erro: " << e.what() << " (ID: " << e.getIdBuscado() << ")\n";
            } catch (const nucleo::ErroDominio& e) {
                std::cerr << "Erro de dominio: " << e.what() << "\n";
            }
        }
    }
};

int main() {
    FrontEndTerminal cli;
    cli.executar();
    return 0;
}