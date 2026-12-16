# Sistema de Gerenciamento — Arquitetura Desacoplada (C++ e Qt6)

Projeto desenvolvido para a disciplina de Programação Orientada a Objetos (POO), aplicando separação estrita entre a lógica de domínio (**núcleo**) e as interfaces de usuário (**Terminal/CLI** e **Interface Gráfica/Qt6 Widgets**).

---

## Processo de Desenvolvimento e Metodologia

O desenvolvimento deste projeto foi conduzido de forma incremental, priorizando o entendimento da arquitetura antes da implementação final:

1. **Prototipação e Análise Crítica (Blocos A e B):**
   * Inicialmente, o modelo **DeepSeek (DeepThink Search)** foi utilizado para gerar um protótipo exploratório cobrindo os requisitos iniciais de build (Bloco A) e interface gráfica (Bloco B).
   * Após analisar o funcionamento, os acoplamentos e a organização desse protótipo, **o código exploratório foi descartado**. O aprendizado obtido serviu de base para construir o projeto definitivo do zero, passo a passo, com total controle sobre cada componente.

2. **Construção Modular e Depuração Assistida:**
   * A estrutura de diretórios foi definida desde o início separando claramente as interfaces públicas (`include/`) das implementações (`src/`).
   * Com o auxílio do **Gemini Hydrogen**, cada peça do sistema (núcleo, front-end de terminal, front-end gráfico e scripts CMake) foi especificada, gerada sob diretrizes rigorosas e montada manualmente módulo por módulo.
   * A validação contínua foi feita analisando os logs de compilação do **CMake** (com flags estritas `-Wall -Wextra -Wpedantic -Werror`) e executando verificações com `grep` para garantir zero vazamento de dependências do Qt no núcleo.

3. **Controle de Versão Incremental (Git):**
   * Cada etapa concluída e validada foi registrada por meio de commits atômicos no Git, garantindo pontos seguros de restauração (rollback) caso alguma alteração introduzisse regressões ou quebras de compilação.

---

## Estrutura do Projeto

```text
meu_projeto/
├── CMakeLists.txt              # Configuração de build condicional (CONSTRUIR_GUI)
├── DECISAO.md                  # Documentação de como compilar e executar
├── README.md                   # Documentação do processo e instruções de uso
├── include/
│   ├── nucleo/
│   │   └── Sistema.hpp         # Domínio puro: Colecao<T>, variant, exceções e interfaces
│   └── gui/
│       └── MainWindow.hpp      # Declaração da janela principal em Qt6
└── src/
    ├── nucleo/
    │   └── Sistema.cpp         # Implementação das regras de negócio (100% livre de Qt)
    ├── cli/
    │   └── main_cli.cpp        # Front-end de linha de comando (app_cli)
    └── gui/
        ├── MainWindow.cpp      # Fronteira de conversão (std::string <-> QString) e slots
        └── main_gui.cpp        # Ponto de entrada da aplicação gráfica (app_gui)
