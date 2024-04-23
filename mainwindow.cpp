#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    // Vous pouvez définir la taille initiale ici si vous le souhaitez
    this->setMinimumSize(640, 480);
}

MainWindow::~MainWindow() {
    // Nettoyage si nécessaire
}
