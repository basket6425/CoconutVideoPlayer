#ifndef USERINTERFACE_H
#define USERINTERFACE_H

#include <vector>
#include "serie.h"
#include "season.h"

class UserInterface {
public:
    static void displaySeries(const std::vector<Serie*>& series);
    static void displayEpisodes(const std::vector<Episode*>& episodes);
    static void displaySeasons(const std::vector<Season*>& seasons);
    static void displayAllStructure(const std::vector<Serie*>& series);
    static void watchEpisode(Episode* episode);
    static void displayError();
};

#endif // USERINTERFACE_H
