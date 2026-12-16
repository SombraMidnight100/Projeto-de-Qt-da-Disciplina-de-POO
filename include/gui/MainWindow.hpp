#ifndef GUI_MAINWINDOW_HPP
#define GUI_MAINWINDOW_HPP

#include "nucleo/Sistema.hpp"
#include <QLineEdit>
#include <QListWidget>
#include <QMainWindow>
#include <QPushButton>

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    nucleo::Sistema sistema_;
    QLineEdit* campoDescricao_;
    QPushButton* botaoAdicionar_;
    QListWidget* listaRegistros_;

    void atualizarLista();

private slots:
    void aoClicarAdicionar();

public:
    explicit MainWindow(QWidget* parent = nullptr);
};

#endif // GUI_MAINWINDOW_HPP