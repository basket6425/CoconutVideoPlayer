#include "userInterface.h"
#include <iostream>
#include <algorithm>


void UserInterface::displaySeries(const std::vector<Serie*>& series) {
    for (const Serie* serie : series) {
        std::cout << "ID: " << serie->getId() << ", Name: " << serie->getName() << ", URL: " << serie->getUrl() << std::endl;
    }
}

void UserInterface::displayEpisodes(const std::vector<Episode*>& episodes) {
    // Créer une copie du vecteur d'épisodes pour ne pas modifier l'original
    std::vector<Episode*> sortedEpisodes = episodes;

    // Trier les épisodes en fonction de leur numéro
    std::sort(sortedEpisodes.begin(), sortedEpisodes.end(), [](const Episode* a, const Episode* b) {
        return a->getNumber() < b->getNumber();
    });

    // Afficher les épisodes triés
    for (const Episode* episode : sortedEpisodes) {
        std::cout << "Serie ID: " << episode->getSerieId() << ", Title: " << episode->getTitle() << " , Url: " + episode->getUrl()<< ", Number: " << episode->getNumber() << std::endl;
    }
}


void UserInterface::watchEpisode(Episode* episode) {
    // implémenter la logique de lecture d'un épisode
}

void UserInterface::displayError() {
    std::cout << "Une erreur s'est produite." << std::endl;
}
