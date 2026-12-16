#include "gui/MainWindow.hpp"
#include <QHBoxLayout>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QWidget>
#include <stdexcept>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Sistema - Interface Grafica (Qt6)");
    resize(450, 320);

    auto* central = new QWidget(this);
    auto* layoutPrincipal = new QVBoxLayout(central);
    auto* layoutSuperior = new QHBoxLayout();

    campoDescricao_ = new QLineEdit(this);
    campoDescricao_->setPlaceholderText("Digite a descricao do registro...");

    botaoAdicionar_ = new QPushButton("Adicionar", this);

    layoutSuperior->addWidget(campoDescricao_);
    layoutSuperior->addWidget(botaoAdicionar_);

    listaRegistros_ = new QListWidget(this);

    layoutPrincipal->addLayout(layoutSuperior);
    layoutPrincipal->addWidget(listaRegistros_);

    setCentralWidget(central);

    connect(botaoAdicionar_, &QPushButton::clicked, this, &MainWindow::aoClicarAdicionar);
    connect(campoDescricao_, &QLineEdit::returnPressed, this, &MainWindow::aoClicarAdicionar);
}

void MainWindow::aoClicarAdicionar() {
    try {
        // FRONTEIRA: Converte QString (GUI) -> std::string (Núcleo)
        std::string descricao = campoDescricao_->text().toStdString();

        sistema_.adicionar(descricao);

        campoDescricao_->clear();
        atualizarLista();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Aviso", QString::fromStdString(e.what()));
    }
}

void MainWindow::atualizarLista() {
    listaRegistros_->clear();
    for (const auto& reg : sistema_.listar()) {
        // FRONTEIRA: Converte std::string (Núcleo) -> QString (GUI)
        QString texto = QString("[%1] %2 (%3)")
                            .arg(reg.id)
                            .arg(QString::fromStdString(reg.descricao))
                            .arg(reg.ativo ? "Ativo" : "Inativo");
        listaRegistros_->addItem(texto);
    }
}