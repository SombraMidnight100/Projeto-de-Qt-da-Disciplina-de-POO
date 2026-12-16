#ifndef GUI_MAINWINDOW_HPP
#define GUI_MAINWINDOW_HPP

#include "nucleo/Sistema.hpp"
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QWidget>

class MainWindow : public QWidget {
    Q_OBJECT

private:
    nucleo::Sistema sistema_;

    // Widgets obrigatórios (Requisito B3)
    QLabel* labelStatus_;
    QLineEdit* campoDescricao_;
    QPushButton* botaoAdicionar_;
    QPushButton* botaoAlternar_;
    QListWidget* listaRegistros_;

    void atualizarTela();

private slots:
    void aoClicarAdicionar();
    void aoClicarAlternar();

public:
    explicit MainWindow(QWidget* parent = nullptr);
};

#endif // GUI_MAINWINDOW_HPP