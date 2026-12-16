#include "nucleo/Sistema.hpp"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

void exibirMenu() {
    std::cout << "\n=== SISTEMA (TERMINAL) ===\n"
              << "1. Adicionar registro\n"
              << "2. Listar registros\n"
              << "3. Alternar status (ativo/inativo)\n"
              << "4. Remover registro\n"
              << "0. Sair\n"
              << "Escolha: ";
}

int main() {
    nucleo::Sistema sistema;
    int opcao = -1;

    while (opcao != 0) {
        exibirMenu();
        if (!(std::cin >> opcao)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entrada invalida.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        try {
            if (opcao == 1) {
                std::cout << "Descricao: ";
                std::string desc;
                std::getline(std::cin, desc);
                int id = sistema.adicionar(desc);
                std::cout << "Adicionado com ID " << id << ".\n";
            } else if (opcao == 2) {
                const auto& lista = sistema.listar();
                std::cout << "\n--- Registros (" << sistema.contarAtivos() << " ativos) ---\n";
                for (const auto& reg : lista) {
                    std::cout << "[" << reg.id << "] "
                              << (reg.ativo ? "(Ativo)   " : "(Inativo) ")
                              << reg.descricao << "\n";
                }
            } else if (opcao == 3) {
                std::cout << "ID para alternar status: ";
                int id = 0;
                std::cin >> id;
                sistema.alternarStatus(id);
                std::cout << "Status atualizado.\n";
            } else if (opcao == 4) {
                std::cout << "ID para remover: ";
                int id = 0;
                std::cin >> id;
                sistema.remover(id);
                std::cout << "Registro removido.\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "Erro: " << e.what() << "\n";
        }
    }

    return 0;
}