#ifndef USERINTERFACE_H
#define USERINTERFACE_H

#include <vector>
#include "serie.h"

class UserInterface {
public:
    static void displaySeries(const std::vector<Serie*>& series);
    static void displayEpisodes(const std::vector<Episode*>& episodes);
    static void watchEpisode(Episode* episode);
    static void displayError();
};

#endif // USERINTERFACE_H
