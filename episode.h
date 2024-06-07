#ifndef EPISODE_H
#define EPISODE_H

#include <string>

// Classe Episode
// Représente un épisode d'une saison dans une série
class Episode {
private:
    int seasonNumber;          // Numéro de la saison à laquelle appartient l'épisode
    std::string title;         // Titre de l'épisode
    std::string url;           // URL de l'épisode (peut être un chemin local ou une URL distante)
    int number;                // Numéro de l'épisode dans la saison

public:
    // Constructeur de la classe Episode
    // Initialise un épisode avec son numéro de saison, son titre, son URL et son numéro
    Episode(int seasonNumber, std::string title, std::string url, int number);

    // Méthode pour obtenir le numéro de la saison
    int getSeasonNumber() const;

    // Méthode pour obtenir le titre de l'épisode
    std::string getTitle() const;

    // Méthode pour obtenir le numéro de l'épisode
    int getNumber() const;

    // Méthode pour obtenir l'URL de l'épisode
    std::string getUrl() const;
};

#endif // EPISODE_H
