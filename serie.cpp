#include "serie.h"

#include <QString>
#include <QDir>
#include <iostream>

Serie::Serie(int id, std::string name, std::string url, std::string coverImageUrl) : id(id), name(name), url(url), coverImageUrl(coverImageUrl) {}

Serie::~Serie() {
    for (Season* season : seasons) {
        delete season;
    }
}

int Serie::getId() const {
    return id;
}

std::string Serie::getName() const {
    return name;
}

std::string Serie::getUrl() const {
    return url;
}

int Serie::getNumberSeasons() const{
    return seasons.size();
}

void Serie::loadSeasons() {
    QString seasonsPath = QString::fromStdString(url);
    QDir seasonsDir(seasonsPath);

    // Récupérer la liste des dossiers (les noms des saisons)
    QStringList seasonNames = seasonsDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);

    if (seasonNames.isEmpty()) {
        // Aucun dossier de saison n'a été trouvé, donc on interprète cela comme une série qui a seulement une saison
        Season *singleSeason = new Season(id,name, 1, "Saison 1", seasonsPath.toStdString());
        seasons.push_back(singleSeason);
        return; // On termine la méthode ici
    }

    // Ajouter chaque saison à la liste seasons si des dossiers de saison sont présents
    foreach (const QString &seasonName, seasonNames) {
        QString seasonFolderPath = seasonsPath + "/" + seasonName;
        // Créer un objet QDir pour le dossier de la saison
        QDir seasonDir(seasonFolderPath);
        if (!seasonDir.exists()) {
            qDebug() << "Le dossier de la saison n'existe pas :" << seasonFolderPath;
            continue;
        }

        // Découper le nom du dossier de la saison pour extraire le numéro de la saison
        QStringList parts = seasonName.split(' ');
        if (parts.size() != 2) {
            qDebug() << "Format de nom de dossier de saison invalide :" << seasonName;
            continue;
        }
        QString seasonNumber = parts[1]; // Le numéro de la saison qui suit après le ' '

        // Créer l'objet Season avec le numéro et le titre de la saison
        Season *season = new Season(id,name, seasonNumber.toInt(), seasonName.toStdString(), seasonFolderPath.toStdString());
        seasons.push_back(season);
    }
}

std::string Serie::getCoverImageUrl() const{
    return coverImageUrl;
}


const std::vector<Season*>& Serie::getSeasons() const {
    return seasons;
}




