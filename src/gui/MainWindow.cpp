#include "nucleo/Sistema.hpp"
#include "gui/MainWindow.hpp"
#include <QHBoxLayout>
#include <QMessageBox>
#include <QVBoxLayout>
#include <stdexcept>

MainWindow::MainWindow(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Sistema - Interface Grafica (Qt Widgets)");
    resize(480, 340);

    // 1. Instanciação dos widgets em código (sem Qt Designer / .ui)
    labelStatus_ = new QLabel("Total: 0 registros (0 ativos)", this);

    campoDescricao_ = new QLineEdit(this);
    campoDescricao_->setPlaceholderText("Digite a descricao do registro...");

    botaoAdicionar_ = new QPushButton("Adicionar", this);
    botaoAlternar_ = new QPushButton("Alternar Status do Selecionado", this);

    listaRegistros_ = new QListWidget(this);

    // 2. Organização por layouts aninhados (Requisito B2 - nada de coordenadas fixas)
    auto* layoutPrincipal = new QVBoxLayout(this);
    auto* layoutEntrada = new QHBoxLayout();

    layoutEntrada->addWidget(campoDescricao_);
    layoutEntrada->addWidget(botaoAdicionar_);

    layoutPrincipal->addWidget(labelStatus_);
    layoutPrincipal->addLayout(layoutEntrada);
    layoutPrincipal->addWidget(listaRegistros_);
    layoutPrincipal->addWidget(botaoAlternar_);

    setLayout(layoutPrincipal);

    // 3. Ligações na sintaxe moderna com ponteiro-para-membro (Requisito B4)
    connect(botaoAdicionar_, &QPushButton::clicked, this, &MainWindow::aoClicarAdicionar);
    connect(botaoAlternar_, &QPushButton::clicked, this, &MainWindow::aoClicarAlternar);
}

void MainWindow::aoClicarAdicionar() {
    try {
        // Fronteira A1: QString -> std::string
        std::string descricao = campoDescricao_->text().toStdString();

        sistema_.adicionar(descricao);

        campoDescricao_->clear();
        atualizarTela();
    } catch (const std::exception& e) {
        // Requisito B5: QMessageBox no caminho de erro (ex: campo vazio)
        QMessageBox::warning(this, "Entrada Invalida", QString::fromStdString(e.what()));
    }
}

void MainWindow::aoClicarAlternar() {
    int linhaAtual = listaRegistros_->currentRow();
    if (linhaAtual < 0) {
        // Requisito B5: QMessageBox quando o usuário tenta agir sem selecionar um item
        QMessageBox::information(this, "Aviso", "Selecione um registro na lista primeiro.");
        return;
    }

    try {
        const auto& registros = sistema_.listar();
        int idSelecionado = registros[static_cast<std::size_t>(linhaAtual)].id;

        sistema_.alternarStatus(idSelecionado);
        atualizarTela();
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erro", QString::fromStdString(e.what()));
    }
}

void MainWindow::atualizarTela() {
    listaRegistros_->clear();
    const auto& registros = sistema_.listar();

    for (const auto& reg : registros) {
        // Fronteira A1: std::string -> QString
        QString linha = QString("[%1] %2 — %3")
                            .arg(reg.id)
                            .arg(QString::fromStdString(reg.descricao))
                            .arg(reg.ativo ? "Ativo" : "Inativo");
        listaRegistros_->addItem(linha);
    }

    // Atualiza o QLabel com dados reais do núcleo
    QString resumo = QString("Total: %1 registro(s) | Ativos: %2")
                         .arg(registros.size())
                         .arg(sistema_.contarAtivos());
    labelStatus_->setText(resumo);
}