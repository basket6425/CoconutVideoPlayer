#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "client.h"
#include <QMainWindow>
#include <QWidget>
#include <QToolButton>
#include <QScrollArea>
#include <QGridLayout>
#include <QStackedWidget>
#include "videoplayer.h"

// Classe MainWindow qui hérite de QMainWindow
// Cette classe gère l'interface principale de l'application
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    // Constructeur de la classe MainWindow
    MainWindow(Client *client, QWidget *parent = nullptr);

private slots:
    // Slot pour retourner à l'accueil
    void backToHome();

    // Slot pour afficher les paramètres
    void showSettings();

    // Slot pour afficher les saisons d'une série
    void showSeasons(const Serie* serie);

    // Slot pour afficher les épisodes d'une saison
    void showEpisodes(const Season* season);

private:
    // Méthode pour configurer l'interface utilisateur
    void setupUi();

    // Méthode pour ajouter des séries au gridLayout
    void addSeriesToGrid(int numberOfSeries, QWidget *seriesWidget, QGridLayout *gridLayout);

    // Méthode pour ajouter des saisons au gridLayout
    void addSeasonsToGrid(const Serie* serie, QWidget *parentWidget, QGridLayout *gridLayout);

    // Méthode pour ajouter des épisodes au gridLayout
    void addEpisodesToGrid(const Season* season, QWidget *parentWidget, QGridLayout *gridLayout);

    // Méthode pour vider le gridLayout
    void clearGrid(QGridLayout *gridLayout);

    // Méthode pour revenir à la fenêtre principale
    void backToMainWindow();

    // Méthode pour trouver une série par son identifiant
    Serie* findSerieById(int id);

    // Méthode pour ajouter un bouton de retour
    QWidget* addReturnButton(QWidget* parentWidget);

    QPushButton *returnButton; // Bouton de retour

    Client *client; // Pointeur vers l'objet Client
    QWidget *centralWidget; // Widget central de la fenêtre
    QVBoxLayout *mainLayout; // Layout principal de la fenêtre
    QScrollArea *scrollArea; // Zone de défilement pour les séries
    QWidget *seriesWidget; // Widget pour contenir les séries
    QGridLayout *gridLayout; // Layout en grille pour afficher les séries, saisons et épisodes
    QRect savedGeometry; // Pour stocker la géométrie de la fenêtre

    const std::vector<Serie*>& series; // Référence vers le vecteur des séries

    VideoPlayer *videoPlayer; // Pointeur vers le lecteur vidéo
};

#endif // MAINWINDOW_H
