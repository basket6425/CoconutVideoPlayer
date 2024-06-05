#include "client.h"
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <iostream>
#include <QString>

Client::Client() {
    urlConnect = "Not Specified";
    series = {};
    connected = 0;
}

void Client::connect() {
    try {
        // Section pour l'accès à un serveur distant

        // Section pour l'accès à des fichiers locaux
        localMedia();

    } catch (const std::exception& e) {
        std::string message = "Failed to connect to server: ";
        message += e.what();

        if (logFile.open(QIODevice::Append))
        {
            QTextStream logStream(&logFile);
            logStream << "Erreur : " << message.c_str() << "\n";
            logFile.close();
        }
    }
}

void Client::disconnect() {
    // Implémenter la logique de déconnexion du serveur
}

void Client::localMedia() {
    urlConnect = "D:/FinDeuxieme/Projet_P2_SP/Ressources/Serie";
    loadSeries();
    connected = 1;
}

//Cherche les séries dans le urlConnect et charge toutes les informations
void Client::loadSeries() {
    QString seriesPath = QString::fromStdString(urlConnect);
    QDir seriesDir(seriesPath);

    // Récupérer la liste des sous-dossiers (les noms des séries)
    QStringList seriesNames = seriesDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);

    int id = 0;
    for (const QString &seriesName : seriesNames) {
        std::string serieUrl = urlConnect + "/" + seriesName.toStdString();
        QString coverImagePath = QString::fromStdString(serieUrl) + "/coverImage.jpg";

        // Vérifier si le fichier coverImage.jpg existe
        std::string coverImageUrl;
        if (QFile::exists(coverImagePath)) {
            coverImageUrl = coverImagePath.toStdString();
        } else {
            coverImageUrl = ":/images/media";  // Chemin par défaut si le fichier n'existe pas
        }

        Serie *serie = new Serie(id, seriesName.toStdString(), serieUrl,coverImageUrl);
        series.push_back(serie);
        qDebug() << "Loaded series:" << seriesName;
        id++;
        serie->loadSeasons();

    }
    std::stringstream message;
    message <<  "Fin load Series , total series : " << series.size() << std::endl;
    if (logFile.open(QIODevice::Append))
    {
        QTextStream logStream(&logFile);
        logStream << "Erreur : " << message.str().c_str() << "\n";
        logFile.close();
    }
}

void Client::refresh(std::string url){
    urlConnect = url;
    series.clear();
    loadSeries();
}

const std::vector<Serie*>& Client::getSeries() {
    return series;
}

bool Client::isConnected() {
    return connected;
}

std::string Client::isConnected_String() {
    std::string result = "Vous n'êtes pas connecté";
    if (connected == 1) {
        result = "Vous êtes connecté";
    }
    return result;
}

Serie* Client::getSerieById(int id) {
    // Parcourez la liste des séries et recherchez celle qui correspond à l'ID donné
    for (Serie* serie : series) {
        if (serie->getId() == id) {
            return serie;
        }
    }
    // Si aucune série ne correspond à l'ID donné, retournez nullptr ou lancez une exception selon le cas.
    return nullptr;
}
