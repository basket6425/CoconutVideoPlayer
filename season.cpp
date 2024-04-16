#include "season.h"

#include <QString>
#include <QDir>
#include <iostream>

Season::Season(int serieId, std::string serieName, int number, std::string name, std::string url)
    : serieId(serieId), serieName(serieName) , number(number), name(name), url(url) {
    loadEpisodes();
}

Season::~Season() {
    for (Episode* episode : episodes) {
        delete episode;
    }
}

int Season::getSerieId() const {
    return serieId;
}

std::string Season::getSerieName() const{
    return serieName;
}

int Season::getNumber() const {
    return number;
}

std::string Season::getName() const {
    return name;
}

std::string Season::getUrl() const {
    return url;
}

int Season::getNumberEpisodes() const{
    return episodes.size();
}

const std::vector<Episode*>& Season::getEpisodes() const {
    return episodes;
}

//charges les episodes pour remplir le vecteur : episodes
void Season::loadEpisodes() {
    QString episodesPath = QString::fromStdString(url);
    QDir episodesDir(episodesPath);

    // Récupérer la liste des fichiers (les noms des épisodes)
    QStringList episodeNames = episodesDir.entryList(QDir::Files | QDir::NoDotAndDotDot);

    // Ajouter chaque épisode à la liste episodes
    foreach (const QString &episodeName, episodeNames) {
        QString episodeFilePath = episodesPath + "/" + episodeName;
        // Créer un objet QFile pour le fichier épisode
        QFile episodeFile(episodeFilePath);
        if (!episodeFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            // Gérer l'erreur si le fichier ne peut pas être ouvert
            qDebug() << "Impossible d'ouvrir le fichier épisode :" << episodeFilePath;
            continue; // Passe au prochain fichier
        }
        // Découper le nom de l'épisode en numéro et titre
        QStringList parts = episodeName.split('_');
        if (parts.size() != 2) {
            qDebug() << "Format de nom d'épisode invalide :" << episodeName;
            continue; // Passe au prochain fichier
        }
        QString episodeNumber = parts[0];
        QString episodeTitle = parts[1].split('.').first(); // Supprime l'extension du fichier

        // Créer l'objet Episode avec le numéro et le titre de l'épisode
        Episode *episode = new Episode(number, episodeTitle.toStdString(), url+"/"+episodeName.toStdString(), episodeNumber.toInt());
        //std::cout << "Numéro de l'épisode : " + episodeNumber << ", Titre de l'épisode :" << episodeTitle << std::endl;
        episodes.push_back(episode);
    }
}
