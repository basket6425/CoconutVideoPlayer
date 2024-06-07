#include "loadingscreen.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QTimer>

LoadingScreen::LoadingScreen(QWidget *parent) : QWidget(parent) {

    this->setStyleSheet("background-color: #c59c7c;");

    // Créé un QFrame pour centrer le contenu
    QFrame *centerFrame = new QFrame(this);
    centerFrame->setStyleSheet("background-color: transparent;"); // Fond transparent

    // Configure le label de bienvenue
    welcomeLabel = new QLabel("Bienvenue sur Coconut Video Player !", centerFrame);
    welcomeLabel->setAlignment(Qt::AlignCenter);
    QFont font("Arial", 40, QFont::Bold);
    welcomeLabel->setStyleSheet("QLabel { color: white; }");
    welcomeLabel->setFont(font);

    // Configure le label qui affichera le GIF
    loadingGifLabel = new QLabel(centerFrame);
    loadingGif = new QMovie(":/images/load"); // Remplace par le chemin d'accès correct au GIF
    if (!loadingGif->isValid()) {
        qDebug() << "Le GIF n'a pas pu être chargé. Vérifiez le chemin et l'intégrité du fichier.";
    } else {
        loadingGif->start();
    }
    loadingGifLabel->setFixedSize(40, 40);
    loadingGifLabel->setScaledContents(true);
    loadingGif->setScaledSize(loadingGifLabel->size());
    loadingGifLabel->setMovie(loadingGif);
    loadingGif->setSpeed(140);
    loadingGif->start(); // Commence l'animation du GIF

    // Crée un layout vertical pour centrer le contenu dans le QFrame
    QVBoxLayout *layout = new QVBoxLayout(centerFrame);
    layout->addWidget(welcomeLabel, 0, Qt::AlignCenter); // Centrer le texte horizontalement et verticalement
    layout->addSpacing(100); // Ajouter un espacement vertical de 20 pixels entre les deux labels
    layout->addWidget(loadingGifLabel, 0, Qt::AlignCenter); // Centrer le GIF horizontalement
    layout->setContentsMargins(0, 120, 0, 30); // Marge de 50 pixels en haut et en bas

    // Utilise un layout vertical pour centrer le QFrame dans la fenêtre principale
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(centerFrame, 0, Qt::AlignCenter); // Centre le QFrame verticalement et horizontalement
    setLayout(mainLayout);
}
