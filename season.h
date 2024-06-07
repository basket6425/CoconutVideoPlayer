#ifndef SEASON_H
#define SEASON_H

#include <string>
#include <vector>
#include "episode.h"

// Classe Season représente une saison d'une série TV avec ses épisodes et métadonnées
class Season {
private:
    int serieId; // Identifiant unique de la série à laquelle appartient cette saison
    std::string serieName; // Nom de la série à laquelle appartient cette saison
    int number; // Numéro de la saison
    std::string name; // Nom de la saison
    std::string url; // URL du répertoire contenant les fichiers de la saison
    std::vector<Episode*> episodes; // Liste des épisodes de la saison

public:
    // Constructeur de la classe Season
    Season(int serieId, std::string serieName, int number, std::string name, std::string url);

    // Destructeur de la classe Season
    ~Season();

    // Méthode pour charger les épisodes de la saison
    void loadEpisodes();

    // Méthode pour obtenir l'identifiant de la série
    int getSerieId() const;

    // Méthode pour obtenir le nom de la série
    std::string getSerieName() const;

    // Méthode pour obtenir le numéro de la saison
    int getNumber() const;

    // Méthode pour obtenir le nom de la saison
    std::string getName() const;

    // Méthode pour obtenir l'URL de la saison
    std::string getUrl() const;

    // Méthode pour obtenir la liste des épisodes de la saison
    const std::vector<Episode*>& getEpisodes() const;

    // Méthode pour obtenir le nombre d'épisodes de la saison
    int getNumberEpisodes() const;
};

#endif // SEASON_H
