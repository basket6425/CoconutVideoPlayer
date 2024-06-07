#include "episode.h"

// Constructeur de la classe Episode
// Initialise les attributs de l'épisode avec les valeurs fournies
Episode::Episode(int seasonNumber, std::string title, std::string url, int number)
    : seasonNumber(seasonNumber), title(title), url(url), number(number) {}

// Méthode pour obtenir le numéro de la saison de l'épisode
int Episode::getSeasonNumber() const {
    return seasonNumber;
}

// Méthode pour obtenir le titre de l'épisode
std::string Episode::getTitle() const {
    return title;
}

// Méthode pour obtenir le numéro de l'épisode dans la saison
int Episode::getNumber() const {
    return number;
}

// Méthode pour obtenir l'URL de l'épisode
std::string Episode::getUrl() const {
    return url;
}
