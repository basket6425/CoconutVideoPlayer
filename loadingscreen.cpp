#include "loadingscreen.h"
#include <QVBoxLayout>
#include <QFrame>

LoadingScreen::LoadingScreen(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Coconut Video Player"); // Titre de la fenêtre

    this->setStyleSheet("background-color: #c59c7c;");

    // Créer un QFrame pour centrer le contenu
    QFrame *centerFrame = new QFrame(this);
    centerFrame->setStyleSheet("background-color: transparent;"); // Fond transparent

    // Configurer le label de bienvenue
    welcomeLabel = new QLabel("Bienvenue sur Coconut Video Player !", centerFrame);
    welcomeLabel->setAlignment(Qt::AlignCenter);
    QFont font("Arial", 40, QFont::Bold);
    welcomeLabel->setStyleSheet("QLabel { color: white; }");
    welcomeLabel->setFont(font);

    // Configurer le label qui affichera le GIF
    loadingGifLabel = new QLabel(centerFrame);
    loadingGif = new QMovie(":/images/load"); // Remplacer par le chemin d'accès correct au GIF
    if (!loadingGif->isValid()) {
        qDebug() << "Le GIF n'a pas pu être chargé. Vérifiez le chemin et l'intégrité du fichier.";
    } else {
        loadingGif->start();
    }
    loadingGifLabel->setFixedSize(40, 40);
    loadingGifLabel->setScaledContents(true); // Cela permet de redimensionner le contenu du QLabel pour remplir l'espace disponible
    loadingGif->setScaledSize(loadingGifLabel->size()); // Assurez-vous que le QMovie connaît la taille souhaitée
    loadingGifLabel->setMovie(loadingGif);
    loadingGif->setSpeed(140);
    loadingGif->start(); // Commencer l'animation du GIF

    // Créer un layout vertical pour centrer le contenu dans le QFrame
    QVBoxLayout *layout = new QVBoxLayout(centerFrame);
    layout->addWidget(welcomeLabel, 0, Qt::AlignCenter); // Centrer le texte horizontalement et verticalement
    layout->addSpacing(100); // Ajouter un espacement vertical de 20 pixels entre les deux labels
    layout->addWidget(loadingGifLabel, 0, Qt::AlignCenter); // Centrer le GIF horizontalement

    // Ajouter une marge entre les éléments du layout
    layout->setContentsMargins(0, 120, 0, 50); // Marge de 50 pixels en haut et en bas

    // Utiliser un layout vertical pour centrer le QFrame dans la fenêtre principale
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(centerFrame, 0, Qt::AlignCenter); // Centrer le QFrame verticalement et horizontalement
    setLayout(mainLayout);
}
