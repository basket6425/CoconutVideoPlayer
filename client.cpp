#include "client.h"
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <iostream>
#include <QString>

// Déclaration d'une constante pour le titre de la fenêtre
const QString Client::WINDOW_TITLE = "Coconut Video Player";

// Constructeur de la classe Client
Client::Client() {
    urlConnect = "Not Specified"; // Initialisation de l'URL de connexion
    series = {};                  // Initialisation de la liste des séries
    connected = 0;                // Initialisation de l'état de connexion
}

// Méthode pour se connecter au serveur ou aux fichiers locaux
void Client::connect() {
    try {
        // Section pour l'accès à un serveur distant (non implémentée)

        // Section pour l'accès à des fichiers locaux
        localMedia();

    } catch (const std::exception& e) {
        // Gestion des exceptions en cas d'erreur de connexion
        std::string message = "Failed to connect to server: ";
        message += e.what();

        // Enregistrement de l'erreur dans un fichier log
        if (logFile.open(QIODevice::Append)) {
            QTextStream logStream(&logFile);
            logStream << "Erreur : " << message.c_str() << "\n";
            logFile.close();
        }
    }
}

// Méthode pour se déconnecter du serveur (à implémenter)
void Client::disconnect() {
    // Implémenter la logique de déconnexion du serveur
}

// Méthode pour charger les médias locaux
void Client::localMedia() {
    urlConnect = "D:/FinDeuxieme/Projet_P2_SP/Ressources/Serie"; // Chemin local des séries
    loadSeries();  // Charger les séries depuis le chemin local
    connected = 1; // Mettre à jour l'état de connexion
}

// Méthode pour charger les séries depuis le chemin spécifié dans urlConnect
void Client::loadSeries() {
    QString seriesPath = QString::fromStdString(urlConnect); // Convertir le chemin en QString
    QDir seriesDir(seriesPath);  // Créer un QDir pour le chemin des séries

    // Récupérer la liste des sous-dossiers (les noms des séries)
    QStringList seriesNames = seriesDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);

    int id = 0; // Identifiant de la série
    for (const QString &seriesName : seriesNames) {
        // Construire l'URL de la série
        std::string serieUrl = urlConnect + "/" + seriesName.toStdString();
        QString coverImagePath = QString::fromStdString(serieUrl) + "/coverImage.jpg";

        // Vérifier si le fichier coverImage.jpg existe
        std::string coverImageUrl;
        if (QFile::exists(coverImagePath)) {
            coverImageUrl = coverImagePath.toStdString(); // Utiliser l'image de couverture si elle existe
        } else {
            coverImageUrl = ":/images/media";  // Chemin par défaut si le fichier n'existe pas
        }

        // Créer un nouvel objet Serie et l'ajouter à la liste
        Serie *serie = new Serie(id, seriesName.toStdString(), serieUrl, coverImageUrl);
        series.push_back(serie);
        qDebug() << "Loaded series:" << seriesName;
        id++;
        serie->loadSeasons(); // Charger les saisons de la série
    }

    // Enregistrer un message dans le fichier log
    std::stringstream message;
    message <<  "Fin load Series , total series : " << series.size() << std::endl;
    if (logFile.open(QIODevice::Append)) {
        QTextStream logStream(&logFile);
        logStream << "Message : " << message.str().c_str() << "\n";
        logFile.close();
    }
}

// Méthode pour rafraîchir la liste des séries en spécifiant un nouveau chemin
void Client::refresh(std::string url) {
    urlConnect = url; // Mettre à jour l'URL de connexion
    series.clear();   // Vider la liste des séries
    loadSeries();     // Recharger les séries depuis le nouveau chemin
}

// Méthode pour obtenir la liste des séries
const std::vector<Serie*>& Client::getSeries() {
    return series;
}

// Méthode pour vérifier si le client est connecté
bool Client::isConnected() {
    return connected;
}

// Méthode pour obtenir une chaîne indiquant l'état de connexion
std::string Client::isConnected_String() {
    std::string result = "Vous n'êtes pas connecté";
    if (connected == 1) {
        result = "Vous êtes connecté";
    }
    return result;
}

// Méthode pour obtenir une série par son identifiant
Serie* Client::getSerieById(int id) {
    // Parcours la liste des séries et recherche celle qui correspond à l'ID donné
    for (Serie* serie : series) {
        if (serie->getId() == id) {
            return serie;
        }
    }
    // Si aucune série ne correspond à l'ID donné
    return nullptr;
}
