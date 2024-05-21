#include "MainWindow.h"

#include <QToolBar>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QLabel>
#include <QPixmap>
#include <QToolButton>
#include <QPushButton>
#include <QSlider>
#include <QScrollBar>
#include <QGridLayout>
#include <iostream>

MainWindow::MainWindow(const std::vector<Serie*>& series, QWidget *parent) : QMainWindow(parent), series(series) {
    setupUi();
}

void MainWindow::setupUi() {
    // Barre d'outils latérale
    QToolBar *toolBar = new QToolBar(this);
    toolBar->setOrientation(Qt::Vertical);
    addToolBar(Qt::LeftToolBarArea, toolBar);
    toolBar->setFixedWidth(80);

    // Bouton Accueil dans la barre d'outils
    QToolButton *homeButton = new QToolButton();
    QIcon homeIcon(":/images/home");

    // Définir la taille du bouton
    homeButton->setFixedSize(72, 72);

    // Obtenir une version mise à l'échelle de l'icône à la taille du bouton
    QPixmap scaledPixmap = homeIcon.pixmap(homeButton->size());

    // Définir l'icône avec la version mise à l'échelle
    homeButton->setIcon(QIcon(scaledPixmap));

    // Définir la taille de l'image dans le bouton
    homeButton->setIconSize(homeButton->size());

    toolBar->addWidget(homeButton);

    // Widget central
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Layout principal pour le widget central
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // Espace pour afficher les séries
    QScrollArea *scrollArea = new QScrollArea();
    QWidget *seriesWidget = new QWidget();
    QGridLayout *gridLayout = new QGridLayout(seriesWidget);
    seriesWidget->setLayout(gridLayout);
    scrollArea->setWidget(seriesWidget);
    scrollArea->setWidgetResizable(true); // Assure que le widget intérieur s'ajuste avec le scrollArea
    mainLayout->addWidget(scrollArea);

    // Styles
    toolBar->setStyleSheet("QToolBar { background-color: #d0d0d8; padding: 4px; }");
    homeButton->setStyleSheet("QToolButton { background-color: #d0d0d8; color: white; border-radius: 5px;}"
                              "QToolButton:hover { background-color: #a8a8b7; }");
    scrollArea->setStyleSheet("QScrollArea { border: none; }"
                              "QScrollBar:vertical { background: #333; width: 10px; }"
                              "QScrollBar::handle:vertical { background: #555; }"
                              "QScrollBar::handle:vertical:hover { background: #777; }");

    // Ajouter les séries à la grille
    addSeriesToGrid(series.size(), seriesWidget, gridLayout);
}

void MainWindow::addSeriesToGrid(int numberOfSeries, QWidget *seriesWidget, QGridLayout *gridLayout) {
    const int numberOfColumns = 4;

    for (int i = 0; i < numberOfSeries; ++i) {
        const Serie* serie = series[i];
        QString coverImagePath = QString::fromStdString(serie->getCoverImageUrl());

        QPushButton *seriesButton = new QPushButton(seriesWidget);
        QPixmap pixmap(coverImagePath);

        if (!pixmap.isNull()) {
            seriesButton->setIcon(QIcon(pixmap));
            seriesButton->setIconSize(QSize(175, 175));
            std::cout << "Image found: " << coverImagePath.toStdString() << std::endl;
        } else {
            seriesButton->setText("Image not found");
            std::cout << "Image not found: " << coverImagePath.toStdString() << std::endl;
        }

        seriesButton->setFixedSize(175, 175);

        QLabel *nameLabel = new QLabel(QString::fromStdString(serie->getName()), seriesWidget);
        nameLabel->setAlignment(Qt::AlignCenter);

        QWidget *container = new QWidget(seriesWidget);
        QVBoxLayout *vLayout = new QVBoxLayout(container);
        vLayout->addWidget(seriesButton);
        vLayout->addWidget(nameLabel);
        vLayout->setAlignment(Qt::AlignHCenter);
        container->setLayout(vLayout);

        int row = i / numberOfColumns;
        int col = i % numberOfColumns;
        gridLayout->addWidget(container, row, col);
    }
}
