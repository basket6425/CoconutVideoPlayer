#include "season.h"

#include <QString>
#include <QDir>


// Constructeur de la classe Season
// Initialise les membres de la classe et charge les épisodes associés
Season::Season(int serieId, std::string serieName, int number, std::string name, std::string url)
    : serieId(serieId), serieName(serieName), number(number), name(name), url(url) {
    loadEpisodes();
}

// Destructeur de la classe Season
// Libère la mémoire allouée pour les épisodes
Season::~Season() {
    for (Episode* episode : episodes) {
        delete episode;
    }
}

// Retourne l'ID de la série à laquelle appartient cette saison
int Season::getSerieId() const {
    return serieId;
}

// Retourne le nom de la série à laquelle appartient cette saison
std::string Season::getSerieName() const {
    return serieName;
}

// Retourne le numéro de la saison
int Season::getNumber() const {
    return number;
}

// Retourne le nom de la saison
std::string Season::getName() const {
    return name;
}

// Retourne l'URL de la saison
std::string Season::getUrl() const {
    return url;
}

// Retourne le nombre d'épisodes dans cette saison
int Season::getNumberEpisodes() const {
    return episodes.size();
}

// Retourne une référence constante au vecteur des épisodes de cette saison
const std::vector<Episode*>& Season::getEpisodes() const {
    return episodes;
}

// Charge les épisodes pour remplir le vecteur episodes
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

        // Découper le nom de l'épisode en numéro et titre, exemple : 01_titre
        QStringList parts = episodeName.split('_');
        if (parts.size() != 2) {
            qDebug() << "Format de nom d'épisode invalide :" << episodeName;
            continue; // Passe au prochain fichier
        }
        QString episodeNumber = parts[0];
        QString episodeTitle = parts[1].split('.').first(); // Supprime l'extension du fichier

        // Créer l'objet Episode avec le numéro et le titre de l'épisode
        Episode *episode = new Episode(number, episodeTitle.toStdString(), url + "/" + episodeName.toStdString(), episodeNumber.toInt());
        episodes.push_back(episode);
    }
}
