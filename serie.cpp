#include "serie.h"

#include <QString>
#include <QDir>

// Constructeur de la classe Serie
// Initialise une série avec un ID, un nom, une URL et l'URL de l'image de couverture
Serie::Serie(int id, std::string name, std::string url, std::string coverImageUrl)
    : id(id), name(name), url(url), coverImageUrl(coverImageUrl) {}

// Destructeur de la classe Serie
// Libère la mémoire allouée pour chaque saison de la série
Serie::~Serie() {
    for (Season* season : seasons) {
        delete season;
    }
}

// Retourne l'ID de la série
int Serie::getId() const {
    return id;
}

// Retourne le nom de la série
std::string Serie::getName() const {
    return name;
}

// Retourne l'URL de la série
std::string Serie::getUrl() const {
    return url;
}

// Retourne le nombre de saisons de la série
int Serie::getNumberSeasons() const {
    return seasons.size();
}

// Charge les saisons de la série à partir du système de fichiers
void Serie::loadSeasons() {
    QString seasonsPath = QString::fromStdString(url);
    QDir seasonsDir(seasonsPath);

    // Récupérer la liste des dossiers représentant les saisons
    QStringList seasonNames = seasonsDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);

    if (seasonNames.isEmpty()) {
        // Si aucun dossier de saison n'est trouvé, considérer que la série a une seule saison
        Season *singleSeason = new Season(id, name, 1, "Saison 1", seasonsPath.toStdString());
        seasons.push_back(singleSeason);
        return; // Terminer la méthode ici
    }

    // Ajouter chaque saison trouvée à la liste des saisons
    foreach (const QString &seasonName, seasonNames) {
        QString seasonFolderPath = seasonsPath + "/" + seasonName;
        QDir seasonDir(seasonFolderPath);
        if (!seasonDir.exists()) {
            qDebug() << "Le dossier de la saison n'existe pas :" << seasonFolderPath;
            continue;
        }

        // Extraire le numéro de la saison du nom du dossier
        QStringList parts = seasonName.split(' ');
        if (parts.size() != 2) {
            qDebug() << "Format de nom de dossier de saison invalide :" << seasonName;
            continue;
        }
        QString seasonNumber = parts[1]; // Le numéro de la saison

        // Créer l'objet Season et l'ajouter à la liste des saisons
        Season *season = new Season(id, name, seasonNumber.toInt(), seasonName.toStdString(), seasonFolderPath.toStdString());
        seasons.push_back(season);
    }
}

// Retourne l'URL de l'image de couverture de la série
std::string Serie::getCoverImageUrl() const {
    return coverImageUrl;
}

// Retourne la liste des saisons de la série
const std::vector<Season*>& Serie::getSeasons() const {
    return seasons;
}
