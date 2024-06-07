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
#include <QDialog>
#include <QLineEdit>
#include <QFileDialog>
#include <QDebug>

// Constructeur de la classe MainWindow
// Initialise les composants de l'interface utilisateur et les données des séries
MainWindow::MainWindow(Client *client, QWidget *parent) : QMainWindow(parent), series(client->getSeries()), videoPlayer(nullptr) {
    this->client = client;
    setupUi();
    addSeriesToGrid(series.size(), seriesWidget, gridLayout);
}

// Méthode pour configurer l'interface utilisateur
void MainWindow::setupUi() {
    // Création de la barre d'outils latérale
    QToolBar *toolBar = new QToolBar(this);
    toolBar->setOrientation(Qt::Vertical);
    addToolBar(Qt::LeftToolBarArea, toolBar);
    toolBar->setFixedWidth(80);
    toolBar->setMovable(false);

    // Création des boutons de la barre d'outils
    QPushButton *homeButton = new QPushButton();
    QPushButton *settingsButton = new QPushButton();

    QIcon homeIcon(":/images/home");
    QIcon settingsIcon(":/images/settings");

    // Définir la taille des boutons
    homeButton->setFixedSize(72, 72);
    settingsButton->setFixedSize(72, 72);

    // Obtenir une version mise à l'échelle de l'icône à la taille du bouton
    QPixmap scaledPixmapHome = homeIcon.pixmap(homeButton->size());
    QPixmap scaledPixmapSettings = settingsIcon.pixmap(settingsButton->size());

    // Définir l'icône avec la version mise à l'échelle
    homeButton->setIcon(QIcon(scaledPixmapHome));
    settingsButton->setIcon(QIcon(scaledPixmapSettings));

    // Définir la taille de l'image dans le bouton
    homeButton->setIconSize(QSize(45, 45));
    settingsButton->setIconSize(QSize(32, 32));

    // Ajouter des espaces pour centrer les boutons dans la barre d'outils
    QWidget *spacerMiddle = new QWidget();
    spacerMiddle->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    toolBar->addWidget(homeButton);
    toolBar->addWidget(spacerMiddle);
    toolBar->addWidget(settingsButton);

    // Création du widget central
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Layout principal pour le widget central
    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 40, 5, 20);
    mainLayout->setSpacing(0);
    centralWidget->setLayout(mainLayout);
    centralWidget->setStyleSheet("background-color: #73533c;");

    // Espace pour afficher les séries
    scrollArea = new QScrollArea();
    seriesWidget = new QWidget();
    gridLayout = new QGridLayout(seriesWidget);
    seriesWidget->setLayout(gridLayout);
    scrollArea->setWidget(seriesWidget);
    scrollArea->setWidgetResizable(true);
    mainLayout->addWidget(scrollArea);

    // Styles des composants
    toolBar->setStyleSheet("QToolBar { background-color: #d0d0d8; padding: 4px; }");
    homeButton->setStyleSheet("QPushButton { background-color: #d0d0d8; color: white; border-radius: 10px;}"
                              "QPushButton:hover { background-color: #aaaaaa; }");
    settingsButton->setStyleSheet("QPushButton { background-color: #d0d0d8; color: white; border-radius: 10px;}"
                                  "QPushButton:hover { background-color: #aaaaaa; }");
    scrollArea->setStyleSheet("QScrollArea { border: none; }"
                              "QScrollBar:vertical { background: #d0d0d8; width: 10px; }"
                              "QScrollBar::handle:vertical { background: #c59c7c; }"
                              "QScrollBar::handle:vertical:hover { background: #e47c00; }");

    // Connexions des boutons de la barre d'outils
    connect(homeButton, &QPushButton::clicked, [this]() {
        backToHome();
    });

    connect(settingsButton, &QPushButton::clicked, [this]() {
        showSettings();
    });
}

// Méthode pour ajouter des séries au grid layout
void MainWindow::addSeriesToGrid(int numberOfSeries, QWidget *parentWidget, QGridLayout *gridLayout) {
    clearGrid(gridLayout);

    const int numberOfColumns = 4;

    for (int i = 0; i < numberOfSeries; ++i) {
        const Serie* serie = series[i];
        QString coverImagePath = QString::fromStdString(serie->getCoverImageUrl());

        QPushButton *seriesButton = new QPushButton(parentWidget);
        seriesButton->setStyleSheet("QPushButton {border-radius: 5px;}"
                                    "QPushButton:hover { background-color: #ff9a00; }");

        QPixmap pixmap(coverImagePath);

        if (!pixmap.isNull()) {
            seriesButton->setIcon(QIcon(pixmap));
            seriesButton->setIconSize(QSize(236, 138));
        } else {
            seriesButton->setText("Image not found");
        }

        seriesButton->setFixedSize(245, 140);

        QLabel *nameLabel = new QLabel(QString::fromStdString(serie->getName()), parentWidget);
        nameLabel->setAlignment(Qt::AlignCenter);
        nameLabel->setStyleSheet("QLabel { color: #efeef6; }");
        QFont font("Arial", 12, QFont::Bold);
        nameLabel->setFont(font);

        QWidget *container = new QWidget(parentWidget);
        container->setFixedSize(253, 210);
        QVBoxLayout *vLayout = new QVBoxLayout(container);
        vLayout->setSpacing(0);
        vLayout->addWidget(seriesButton);
        vLayout->addWidget(nameLabel);
        vLayout->setAlignment(seriesButton, Qt::AlignHCenter);
        vLayout->setAlignment(nameLabel, Qt::AlignHCenter);
        container->setLayout(vLayout);

        int row = i / numberOfColumns;
        int col = i % numberOfColumns;
        gridLayout->addWidget(container, row, col);

        // Connecter le bouton de la série à la méthode showSeasons
        connect(seriesButton, &QPushButton::clicked, [this, serie]() {
            showSeasons(serie);
        });
    }
}

// Méthode pour ajouter des saisons au grid layout
void MainWindow::addSeasonsToGrid(const Serie* serie, QWidget *parentWidget, QGridLayout *gridLayout) {
    clearGrid(gridLayout);

    const int numberOfColumns = 4;
    const std::vector<Season*>& seasons = serie->getSeasons();

    QWidget* returnContainer = addReturnButton(parentWidget);

    connect(returnButton, &QPushButton::clicked, [this]() {
        backToHome();
    });

    gridLayout->addWidget(returnContainer, 0, 0);

    for (int i = 0; i < seasons.size(); ++i) {
        const Season* season = seasons[i];
        QString seasonNumber = QString("Saison %1").arg(i + 1);

        QPushButton *seasonButton = new QPushButton(parentWidget);
        seasonButton->setStyleSheet("QPushButton { background-color: #c59c7c; border-radius: 5px;}"
                                    "QPushButton:hover { background-color: #ff9a00; }");
        QString defaultImagePath = ":/images/season";  // Chemin de l'image par défaut
        QPixmap pixmap(defaultImagePath);

        seasonButton->setIcon(QIcon(pixmap));
        seasonButton->setIconSize(QSize(236, 138));
        seasonButton->setFixedSize(245, 140);

        QLabel *nameLabel = new QLabel(seasonNumber, parentWidget);
        nameLabel->setAlignment(Qt::AlignCenter);
        nameLabel->setStyleSheet("QLabel { color: #efeef6; }");
        QFont font("Arial", 12, QFont::Bold);
        nameLabel->setFont(font);

        QWidget *container = new QWidget(parentWidget);
        container->setFixedSize(253, 210);
        QVBoxLayout *vLayout = new QVBoxLayout(container);
        vLayout->setSpacing(0);
        vLayout->addWidget(seasonButton);
        vLayout->addWidget(nameLabel);
        vLayout->setAlignment(seasonButton, Qt::AlignHCenter);
        vLayout->setAlignment(nameLabel, Qt::AlignHCenter);
        container->setLayout(vLayout);

        int row = (i + 1) / numberOfColumns;
        int col = (i + 1) % numberOfColumns;
        gridLayout->addWidget(container, row, col);

        // Connecter le bouton de la saison à la méthode showEpisodes
        connect(seasonButton, &QPushButton::clicked, [this, season]() {
            showEpisodes(season);
        });

    }
}

// Méthode pour ajouter des épisodes au grid layout
void MainWindow::addEpisodesToGrid(const Season* season, QWidget *parentWidget, QGridLayout *gridLayout) {
    clearGrid(gridLayout);

    const int numberOfColumns = 4;
    const std::vector<Episode*>& episodes = season->getEpisodes();

    QWidget* returnContainer = addReturnButton(parentWidget);

    connect(returnButton, &QPushButton::clicked, [this, season]() {
        int idSerie = season->getSerieId();
        showSeasons(findSerieById(idSerie)); // Retourner à la vue des saisons
    });

    gridLayout->addWidget(returnContainer, 0, 0);

    if(episodes.size() == 0){
        QString noEpisodes = QString("Aucun épisode disponible !");

        QLabel *nameLabel = new QLabel(noEpisodes, parentWidget);
        nameLabel->setAlignment(Qt::AlignCenter);
        nameLabel->setStyleSheet("QLabel { color: #efeef6; }");
        QFont font("Arial", 12, QFont::Bold);
        nameLabel->setFont(font);

        QWidget *container = new QWidget(parentWidget);
        container->setFixedSize(253, 210);
        QVBoxLayout *vLayout = new QVBoxLayout(container);
        vLayout->setSpacing(0);
        vLayout->addWidget(nameLabel);
        vLayout->setAlignment(nameLabel, Qt::AlignHCenter);
        container->setLayout(vLayout);

        int row = (1) / numberOfColumns;
        int col = (1) % numberOfColumns;
        gridLayout->addWidget(container, row, col);

    } else {

        for (int i = 0; i < episodes.size(); ++i) {
            const Episode* episode = episodes[i];
            QString episodeNumber = QString("Épisode %1").arg(i + 1);

            QPushButton *episodeButton = new QPushButton(parentWidget);
            episodeButton->setStyleSheet("QPushButton { background-color: #c59c7c; border-radius: 5px;}"
                                         "QPushButton:hover { background-color: #ff9a00; }");
            QString defaultImagePath = ":/images/episode";  // Chemin de l'image par défaut
            QPixmap pixmap(defaultImagePath);

            episodeButton->setIcon(QIcon(pixmap));
            episodeButton->setIconSize(QSize(170, 110));

            episodeButton->setFixedSize(245, 140);

            QLabel *nameLabel = new QLabel(episodeNumber, parentWidget);
            nameLabel->setAlignment(Qt::AlignCenter);
            nameLabel->setStyleSheet("QLabel { color: #efeef6; }");
            QFont font("Arial", 12, QFont::Bold);
            nameLabel->setFont(font);

            QWidget *container = new QWidget(parentWidget);
            container->setFixedSize(253, 210);
            QVBoxLayout *vLayout = new QVBoxLayout(container);
            vLayout->setSpacing(0);
            vLayout->addWidget(episodeButton);
            vLayout->addWidget(nameLabel);
            vLayout->setAlignment(episodeButton, Qt::AlignHCenter);
            vLayout->setAlignment(nameLabel, Qt::AlignHCenter);
            container->setLayout(vLayout);

            int row = (i + 1) / numberOfColumns;
            int col = (i + 1) % numberOfColumns;
            gridLayout->addWidget(container, row, col);

            connect(episodeButton, &QPushButton::clicked, [this, i, episodes, episode]() {
                savedGeometry = this->geometry(); // Enregistrer la géométrie de la fenêtre actuelle
                videoPlayer = new VideoPlayer(episodes, i);
                if(this->isMaximized()){
                    videoPlayer->showMaximized();
                } else {
                    videoPlayer->resize(this->size()); // Définir la taille de la fenêtre VideoPlayer
                    videoPlayer->show();
                }
                this->hide();
                connect(videoPlayer, &VideoPlayer::stopPressed, this, &MainWindow::backToMainWindow);
                videoPlayer->loadEpisode(QString::fromStdString(episode->getUrl())); // Charger l'épisode dans le lecteur vidéo
                videoPlayer->start(); // Démarrer la lecture
            });
        }
    }
}

// Méthode pour vider le grid layout
void MainWindow::clearGrid(QGridLayout *gridLayout) {
    while (QLayoutItem* item = gridLayout->takeAt(0)) {
        if (QWidget* widget = item->widget()) {
            widget->deleteLater();
        }
        delete item;
    }
}

// Méthode pour afficher les saisons d'une série
void MainWindow::showSeasons(const Serie* serie){
    qDebug() << "Series clicked: " << serie->getName();
    addSeasonsToGrid(serie, seriesWidget, gridLayout);
}

// Méthode pour afficher les épisodes d'une saison
void MainWindow::showEpisodes(const Season* season){
    qDebug() << "Series clicked: " << season->getName();
    addEpisodesToGrid(season, seriesWidget, gridLayout);
}

// Méthode pour revenir à la page d'accueil
void MainWindow::backToHome(){
    addSeriesToGrid(series.size(), seriesWidget, gridLayout);
}

// Méthode pour afficher les paramètres
void MainWindow::showSettings(){
    // Créer la boîte de dialogue des paramètres
    QDialog *settingsDialog = new QDialog(this);
    settingsDialog->setWindowTitle("Paramètres");
    settingsDialog->setWindowIcon(QIcon(":/images/settings"));

    // Créer un layout pour la boîte de dialogue
    QVBoxLayout *dialogLayout = new QVBoxLayout(settingsDialog);

    // Ajouter un label
    QLabel *label = new QLabel("Chemin local du dossier des séries:", settingsDialog);
    dialogLayout->addWidget(label);

    // Créer un layout horizontal pour la textbox et le bouton Parcourir
    QHBoxLayout *hLayout = new QHBoxLayout();

    // Ajouter une textbox
    QLineEdit *textbox = new QLineEdit(settingsDialog);
    textbox->setText(QString::fromStdString(client->urlConnect));
    hLayout->addWidget(textbox);

    // Ajouter un bouton pour ouvrir l'explorateur de fichiers
    QPushButton *browseButton = new QPushButton("Parcourir...", settingsDialog);
    hLayout->addWidget(browseButton);

    // Ajouter le layout horizontal au layout principal
    dialogLayout->addLayout(hLayout);

    // Ajouter un bouton Rafraîchir
    QPushButton *refreshButton = new QPushButton("Rafraîchir", settingsDialog);
    dialogLayout->addWidget(refreshButton);

    // Connecter le bouton Parcourir pour ouvrir QFileDialog pour sélectionner un dossier
    connect(browseButton, &QPushButton::clicked, [textbox, this, settingsDialog]() {
        QString dirPath = QFileDialog::getExistingDirectory(settingsDialog, "Sélectionnez un dossier", QString::fromStdString(this->client->urlConnect));
        if (!dirPath.isEmpty()) {
            textbox->setText(dirPath);
        }
    });

    // Connecter le bouton Rafraîchir à l'appel de la méthode refresh de Client
    connect(refreshButton, &QPushButton::clicked, [this, textbox]() {
        this->client->refresh(textbox->text().toStdString());
        this->addSeriesToGrid(this->series.size(), this->seriesWidget, this->gridLayout); // Mettre à jour la grille avec les nouvelles séries
    });

    settingsDialog->setModal(true);
    settingsDialog->setMinimumSize(380, 120);
    settingsDialog->setMaximumSize(380, 120);
    settingsDialog->resize(380, 120);

    settingsDialog->exec();
}

// Méthode pour retourner à la fenêtre principale après la lecture d'un épisode
void MainWindow::backToMainWindow() {
    qDebug() << "Returning to main window";
    this->show();

    // Restaurer la géométrie de la fenêtre
    if (this->isFullScreen()) {
        qDebug() << "Restoring fullscreen mode";
        this->showFullScreen();
    } else {
        qDebug() << "Restoring normal geometry" << savedGeometry;
        this->setGeometry(savedGeometry);
    }

    if (videoPlayer) {
        qDebug() << "Stopping video player";
        videoPlayer->stop();
        disconnect(videoPlayer, &VideoPlayer::stopPressed, this, &MainWindow::backToMainWindow);
        videoPlayer->close();
        videoPlayer->deleteLater();
        videoPlayer = nullptr;
    }

    qDebug() << "Returned to main window";
}

// Méthode pour trouver une série par son ID
Serie* MainWindow::findSerieById(int id) {
    for (Serie* serie : series) {
        if (serie->getId() == id) {
            return serie;
        }
    }
    return nullptr; // Si aucune série n'est trouvée avec cet ID
}

// Méthode pour ajouter à l'interface un bouton de retour
QWidget* MainWindow::addReturnButton(QWidget* parentWidget){
    // Ajouter le bouton de retour
    returnButton = new QPushButton(parentWidget);
    returnButton->setStyleSheet("QPushButton { background-color: #ff9a00; border-radius: 5px;}"
                                "QPushButton:hover { background-color: #efeef6; }");

    QString returnImagePath = ":/images/return";
    QPixmap returnPixmap(returnImagePath);

    if (!returnPixmap.isNull()) {
        returnButton->setIcon(QIcon(returnPixmap));
        returnButton->setIconSize(QSize(120, 80));
    } else {
        returnButton->setText("Image not found");
    }

    returnButton->setFixedSize(245, 140);

    QLabel *returnLabel = new QLabel(" ", parentWidget);
    returnLabel->setAlignment(Qt::AlignCenter);
    returnLabel->setStyleSheet("QLabel { color: #efeef6; }");
    QFont font("Arial", 12, QFont::Bold);
    returnLabel->setFont(font);

    QWidget *returnContainer = new QWidget(parentWidget);
    returnContainer->setFixedSize(255, 210);
    QVBoxLayout *returnVLayout = new QVBoxLayout(returnContainer);
    returnVLayout->setSpacing(0);
    returnVLayout->addWidget(returnButton);
    returnVLayout->addWidget(returnLabel);
    returnVLayout->setAlignment(returnButton, Qt::AlignHCenter);
    returnVLayout->setAlignment(returnLabel, Qt::AlignHCenter);
    returnContainer->setLayout(returnVLayout);

    return returnContainer;
}
