#include "client.h"
#include <QDebug>
#include <QDir>
#include <iostream>

Client::Client() {
    urlConnect = "Not Specified";
    series = {};
    connected = 0;
}

Client::~Client() {

}

void Client::connect() {
    try {
        //Section pour l'accès à un serveur distant

        //Section pour l'accès à des fichiers locaux
        localMedia();
    } catch (const std::exception& e) {
        std::string message = "Failed to connect to server: ";
        message += e.what();
        qDebug() << message;
    }
}

void Client::disconnect() {
    // implémenter la logique de déconnexion du serveur
}

void Client::localMedia(){
    urlConnect = "D:/FinDeuxieme/Projet_P2_SP/Ressources/Serie";
    loadSeries();
    connected = 1;
}

void Client::loadSeries(){
    QString seriesPath = QString::fromStdString(urlConnect);
    QDir seriesDir(seriesPath);

    // Récupérer la liste des sous-dossiers (les noms des séries)
    QStringList seriesNames = seriesDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);

    // Ajouter chaque nom de série à la liste
    int id = 0;
    foreach (const QString &seriesName, seriesNames) {
        Serie *serie = new Serie(id, seriesName.toStdString(), urlConnect+"/"+seriesName.toStdString());
        series.push_back(serie);
        id++;
        serie->loadEpisodes();
    }
}

const std::vector<Serie*>& Client::getSeries() {
    return series;
}

std::string Client::isConnected(){
    std::string result = "Vous n'êtes pas connecté";
    if(connected == 1){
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
    // Si aucune série ne correspond à l'ID donné, retournez nullptr ou lancez une exception selon votre cas.
    return nullptr;
}
