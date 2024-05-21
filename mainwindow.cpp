#include "MainWindow.h"

#include <QToolBar>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QSlider>
#include <QScrollBar>
#include <QGridLayout>
#include <iostream>

MainWindow::MainWindow(const std::vector<Serie*>& series, QWidget *parent) : QMainWindow(parent), series(series) {
    setupUi();
    addSeriesToGrid(series.size(), seriesWidget, gridLayout);
}

void MainWindow::setupUi() {
    // Barre d'outils latérale
    QToolBar *toolBar = new QToolBar(this);
    toolBar->setOrientation(Qt::Vertical);
    addToolBar(Qt::LeftToolBarArea, toolBar);
    toolBar->setFixedWidth(80);

    // Bouton Accueil dans la barre d'outils
    QPushButton *homeButton = new QPushButton();
    QPushButton *settingsButton = new QPushButton();

    QIcon homeIcon(":/images/home");
    QIcon settingsIcon(":/images/settings");

    // Définir la taille du bouton
    homeButton->setFixedSize(72, 72);
    settingsButton->setFixedSize(72, 72);

    // Obtenir une version mise à l'échelle de l'icône à la taille du bouton
    QPixmap scaledPixmapHome = homeIcon.pixmap(homeButton->size());
    QPixmap scaledPixmapSettings = settingsIcon.pixmap(settingsButton->size());

    // Définir l'icône avec la version mise à l'échelle
    homeButton->setIcon(QIcon(scaledPixmapHome));
    settingsButton->setIcon(QIcon(scaledPixmapSettings));

    // Définir la taille de l'image dans le bouton
    homeButton->setIconSize(QSize(52, 52));
    settingsButton->setIconSize(QSize(47, 47));

    // Ajouter les widgets à la barre d'outils pour centrer le bouton
    QWidget *spacerMiddle = new QWidget();
    spacerMiddle->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    toolBar->addWidget(homeButton);
    toolBar->addWidget(spacerMiddle);
    toolBar->addWidget(settingsButton);

    // Widget central
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Layout principal pour le widget central
    mainLayout = new QVBoxLayout(centralWidget);

    // Espace pour afficher les séries
    scrollArea = new QScrollArea();
    seriesWidget = new QWidget();
    gridLayout = new QGridLayout(seriesWidget);
    seriesWidget->setLayout(gridLayout);
    scrollArea->setWidget(seriesWidget);
    scrollArea->setWidgetResizable(true); // Assure que le widget intérieur s'ajuste avec le scrollArea
    mainLayout->addWidget(scrollArea);

    // Styles
    toolBar->setStyleSheet("QToolBar { background-color: #d0d0d8; padding: 4px; }");
    homeButton->setStyleSheet("QPushButton { background-color: #d0d0d8; color: white; border-radius: 10px;}"
                              "QPushButton:hover { background-color: #a8a8b7; }");
    settingsButton->setStyleSheet("QPushButton { background-color: #d0d0d8; color: white; border-radius: 10px;}"
                                  "QPushButton:hover { background-color: #a8a8b7; }");
    scrollArea->setStyleSheet("QScrollArea { border: none; }"
                              "QScrollBar:vertical { background: #333; width: 10px; }"
                              "QScrollBar::handle:vertical { background: #555; }"
                              "QScrollBar::handle:vertical:hover { background: #777; }");

    connect(homeButton, &QPushButton::clicked, [this]() {
        backToHome();
    });
}

void MainWindow::addSeriesToGrid(int numberOfSeries, QWidget *parentWidget, QGridLayout *gridLayout) {
    clearGrid(gridLayout);

    const int numberOfColumns = 4;

    for (int i = 0; i < numberOfSeries; ++i) {
        const Serie* serie = series[i];
        QString coverImagePath = QString::fromStdString(serie->getCoverImageUrl());

        QPushButton *seriesButton = new QPushButton(parentWidget);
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

        QLabel *nameLabel = new QLabel(QString::fromStdString(serie->getName()), parentWidget);
        nameLabel->setAlignment(Qt::AlignCenter);

        QWidget *container = new QWidget(parentWidget);
        container->setFixedSize(185, 230); // Définir une taille fixe pour le conteneur
        QVBoxLayout *vLayout = new QVBoxLayout(container);
        vLayout->setSpacing(0); // Pour réduire l'espace entre l'image et le texte
        vLayout->addWidget(seriesButton);
        vLayout->addWidget(nameLabel);
        vLayout->setAlignment(seriesButton, Qt::AlignHCenter);
        vLayout->setAlignment(nameLabel, Qt::AlignHCenter);
        container->setLayout(vLayout);

        int row = i / numberOfColumns;
        int col = i % numberOfColumns;
        gridLayout->addWidget(container, row, col);

        // Connecter le bouton à la méthode showSeasons
        connect(seriesButton, &QPushButton::clicked, [this, serie]() {
            showSeasons(serie);
        });
    }
}

void MainWindow::addSeasonsToGrid(const Serie* serie, QWidget *parentWidget, QGridLayout *gridLayout) {
    clearGrid(gridLayout);

    const int numberOfColumns = 4;
    const std::vector<Season*>& seasons = serie->getSeasons();

    for (int i = 0; i < seasons.size(); ++i) {
        const Season* season = seasons[i];
        QString seasonNumber = QString("Season %1").arg(i + 1);  // Numérotation des saisons

        QPushButton *seasonButton = new QPushButton(parentWidget);
        QString defaultImagePath = ":/images/season";  // Chemin de l'image par défaut
        QPixmap pixmap(defaultImagePath);

        if (!pixmap.isNull()) {
            seasonButton->setIcon(QIcon(pixmap));
            seasonButton->setIconSize(QSize(175, 175));
            std::cout << "Image found: " << defaultImagePath.toStdString() << std::endl;
        } else {
            seasonButton->setText("Image not found");
            std::cout << "Image not found: " << defaultImagePath.toStdString() << std::endl;
        }

        seasonButton->setFixedSize(175, 175);

        QLabel *nameLabel = new QLabel(seasonNumber, parentWidget);
        nameLabel->setAlignment(Qt::AlignCenter);

        QWidget *container = new QWidget(parentWidget);
        container->setFixedSize(185, 230); // Définir une taille fixe pour le conteneur
        QVBoxLayout *vLayout = new QVBoxLayout(container);
        vLayout->setSpacing(0); // Pour réduire l'espace entre l'image et le texte
        vLayout->addWidget(seasonButton);
        vLayout->addWidget(nameLabel);
        vLayout->setAlignment(seasonButton, Qt::AlignHCenter);
        vLayout->setAlignment(nameLabel, Qt::AlignHCenter);
        container->setLayout(vLayout);

        int row = i / numberOfColumns;
        int col = i % numberOfColumns;
        gridLayout->addWidget(container, row, col);

        // Connecter le bouton à une fonction de gestion des épisodes
        connect(seasonButton, &QPushButton::clicked, [this, season]() {
            showEpisodes(season);
        });
    }
}

void MainWindow::addEpisodesToGrid(const Season* season, QWidget *parentWidget, QGridLayout *gridLayout) {
    clearGrid(gridLayout);

    const int numberOfColumns = 4;
    const std::vector<Episode*>& episodes = season->getEpisodes();

    for (int i = 0; i < episodes.size(); ++i) {
        const Episode* episode = episodes[i];
        QString episodeName = QString::fromStdString(episode->getTitle());
        QString episodeNumber = QString::number(episode->getNumber());

        QPushButton *episodeButton = new QPushButton(parentWidget);
        episodeButton->setText(episodeName);
        episodeButton->setFixedSize(175, 175);

        QLabel *nameLabel = new QLabel(episodeNumber + " - " + episodeName, parentWidget);
        nameLabel->setAlignment(Qt::AlignCenter);

        QWidget *container = new QWidget(parentWidget);
        container->setFixedSize(185, 230); // Définir une taille fixe pour le conteneur
        QVBoxLayout *vLayout = new QVBoxLayout(container);
        vLayout->setSpacing(0); // Pour réduire l'espace entre l'image et le texte
        vLayout->addWidget(episodeButton);
        vLayout->addWidget(nameLabel);
        vLayout->setAlignment(episodeButton, Qt::AlignHCenter);
        vLayout->setAlignment(nameLabel, Qt::AlignHCenter);
        container->setLayout(vLayout);

        int row = i / numberOfColumns;
        int col = i % numberOfColumns;
        gridLayout->addWidget(container, row, col);

        // Connecter le bouton à une fonction de gestion de l'épisode
        connect(episodeButton, &QPushButton::clicked, [episode]() {
            std::cout << "Episode clicked: " << episode->getTitle() << std::endl;
        });
    }
}

void MainWindow::clearGrid(QGridLayout *gridLayout) {
    while (QLayoutItem* item = gridLayout->takeAt(0)) {
        if (QWidget* widget = item->widget()) {
            widget->deleteLater();
        }
        delete item;
    }
}

void MainWindow::showSeasons(const Serie* serie){
    std::cout << "Series clicked: " << serie->getName() << std::endl;
    addSeasonsToGrid(serie, seriesWidget, gridLayout);
}

void MainWindow::showEpisodes(const Season* season){
    std::cout << "Series clicked: " << season->getName() << std::endl;
    addEpisodesToGrid(season, seriesWidget, gridLayout);
}

void MainWindow::backToHome(){
    addSeriesToGrid(series.size(), seriesWidget, gridLayout);
}
