#ifndef LOADINGSCREEN_H
#define LOADINGSCREEN_H

#include <QWidget>
#include <QLabel>
#include <QMovie>

// Classe LoadingScreen qui hérite de QWidget
// Cette classe gère l'affichage de l'écran de chargement avec un gif animé
class LoadingScreen : public QWidget {
    Q_OBJECT

public:
    // Constructeur de la classe LoadingScreen
    explicit LoadingScreen(QWidget *parent = nullptr);

private:
    QLabel *welcomeLabel;      // Label pour afficher un message de bienvenue
    QLabel *loadingGifLabel;   // Label pour afficher le gif de chargement
    QMovie *loadingGif;        // Objet QMovie pour gérer le gif animé
};

#endif // LOADINGSCREEN_H
