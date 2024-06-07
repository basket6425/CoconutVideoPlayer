#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QString>
#include <vector>
#include "serie.h"
#include <QFile>

// Fichier de log pour enregistrer les erreurs et autres informations
static QFile logFile("log.txt");

// Classe Client
// Gère la connexion et la récupération des données de séries
class Client : public QObject {
    Q_OBJECT

public:
    // Constantes de la classe Client
    static constexpr int MIN_WINDOW_WIDTH = 1000;  // Largeur minimale de la fenêtre
    static constexpr int MIN_WINDOW_HEIGTH = 550; // Hauteur minimale de la fenêtre
    static const QString WINDOW_TITLE;            // Titre de la fenêtre

    // Constructeur de la classe Client
    Client();

    // Méthode pour se connecter et récupérer les données de séries
    void connect();

    // Méthode pour se déconnecter
    void disconnect();

    // Méthode pour vérifier si la connexion est établie
    bool isConnected();

    // Méthode pour obtenir une chaîne de caractères représentant l'état de la connexion
    std::string isConnected_String();

    // Méthode pour obtenir la liste des séries
    const std::vector<Serie*>& getSeries();

    // Méthode pour obtenir une série par son ID
    Serie* getSerieById(int id);

    // URL pour récupérer les séries
    std::string urlConnect;

public slots:
    // Slot pour rafraîchir les données de séries à partir d'une nouvelle URL
    void refresh(std::string url);

private:
    // Méthode pour charger les séries depuis l'URL
    void loadSeries();

    // Méthode pour charger les médias locaux
    void localMedia();

    // Liste des séries
    std::vector<Serie*> series;

    // Indicateur de connexion (0 = déconnecté, 1 = connecté)
    int connected;
};

#endif // CLIENT_H
