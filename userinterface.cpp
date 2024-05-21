#include "userInterface.h"
#include <iostream>
#include <algorithm>
#include <QString>

// Initialisation du membre de données statique en dehors de la classe
const QString UserInterface::WINDOW_TITLE = "Coconut Video Player";

void UserInterface::displaySeries(const std::vector<Serie*>& series, MainWindow* mainWindow) {
    for (const Serie* serie : series) {
        std::cout << "SERIE:    id: " << serie->getId() << ", Name: " << serie->getName() << ", URL: " << serie->getUrl() << ", Number Seasons: "<< serie->getNumberSeasons() << std::endl;

        //QPixmap image(":/images/home");
        //mainWindow->setupUiWithSeries(series);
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
        std::cout << "Episode number: " << episode->getNumber() <<  ", Title: " << episode->getTitle() << ", Season : " << episode->getSeasonNumber() << std::endl;
    }
}

void UserInterface::displaySeasons(const std::vector<Season*>& seasons) {
    // Créer une copie du vecteur des saisons pour ne pas modifier l'original
    std::vector<Season*> sortedSeasons = seasons;

    // Trier les saisons en fonction de leur numéro
    std::sort(sortedSeasons.begin(), sortedSeasons.end(), [](const Season* a, const Season* b) {
        return a->getNumber() < b->getNumber();
    });

    // Afficher les saisons triées
    for (const Season* season : sortedSeasons) {
        std::cout << "Name : " << season->getName() << ", Serie : " << season->getSerieName() << ", Url: " << season->getUrl() << ", Number of episodes : " << season->getNumberEpisodes() << std::endl;
    }
}

void UserInterface::displayAllStructure(const std::vector<Serie*>& series){
    for (const Serie* serie : series) {
        std::cout << "SERIE:   Name: " << serie->getName() << ", Number Seasons: "<< serie->getNumberSeasons() << std::endl;
        for(const Season* season : serie->getSeasons()){
            std::cout << "  SEASON:  " << season->getName() <<  ", Number of episodes : " << season->getNumberEpisodes() << std::endl;
            displayEpisodes(season->getEpisodes());
        }
    }
}

void UserInterface::watchEpisode(Episode* episode) {
    // implémenter la logique de lecture d'un épisode
}

void UserInterface::displayError() {
    std::cout << "Une erreur s'est produite." << std::endl;
}

