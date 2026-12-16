cmake_minimum_required(VERSION 3.16)
project(ProjetoPOO LANGUAGES CXX)

# Padrão C++ moderno
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Requisito A4: Opção para habilitar/desabilitar a construção da GUI
# Por padrão vem ligada (ON). Para compilar sem Qt: cmake -B build -DCONSTRUIR_GUI=OFF
option(CONSTRUIR_GUI "Constrói o front-end gráfico usando Qt6" ON)

# Conjunto de avisos rigorosos da disciplina (Requisito A5)
set(FLAGS_AVISOS
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

# ==============================================================================
# 1. BIBLIOTECA DO NÚCLEO (C++ Puro - Zero Qt, Zero I/O)
# ==============================================================================
add_library(nucleo STATIC
    src/nucleo/Sistema.cpp
)

# Expõe a pasta include/ para quem linkar com o núcleo
target_include_directories(nucleo PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Aplica o portão de avisos ao núcleo
target_compile_options(nucleo PRIVATE ${FLAGS_AVISOS})

# ==============================================================================
# 2. EXECUTÁVEL DO TERMINAL (Requisito A2 e A3)
# ==============================================================================
add_executable(app_cli
    src/cli/main_cli.cpp
)

target_link_libraries(app_cli PRIVATE nucleo)
target_compile_options(app_cli PRIVATE ${FLAGS_AVISOS})

# ==============================================================================
# 3. EXECUTÁVEL DA GUI - CONDICIONAL (Requisitos A3, A4 e A5)
# ==============================================================================
if(CONSTRUIR_GUI)
    # Tudo relacionado ao Qt fica estritamente dentro deste bloco if()
    # Se CONSTRUIR_GUI=OFF, o Qt nem é procurado na máquina
    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    # Necessário para processar macros Q_OBJECT nos cabeçalhos da GUI
    set(CMAKE_AUTOMOC ON)

    add_executable(app_gui
        src/gui/main_gui.cpp
        src/gui/MainWindow.cpp
        include/gui/MainWindow.hpp
    )

    target_include_directories(app_gui PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )

    # Linkar contra Qt6::Widgets importa os cabeçalhos do Qt como SYSTEM (-isystem),
    # impedindo que avisos internos do Qt quebrem o seu -Werror (Requisito A5)
    target_link_libraries(app_gui PRIVATE
        nucleo
        Qt6::Widgets
    )

    # Aplica o portão de avisos apenas ao seu código da GUI
    target_compile_options(app_gui PRIVATE ${FLAGS_AVISOS})
endif()