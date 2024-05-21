#ifndef USERINTERFACE_H
#define USERINTERFACE_H

#include <vector>
#include "serie.h"
#include "season.h"
#include "mainwindow.h"
#include "loadingscreen.h"
#include <QWidget>



class UserInterface {
public:

    static constexpr int MIN_WINDOW_WIDTH = 990;
    static constexpr int MIN_WINDOW_HEIGTH = 550;
    static const QString WINDOW_TITLE;

    static void displaySeries(const std::vector<Serie*>& series, MainWindow* mainWindow);
    static void displayEpisodes(const std::vector<Episode*>& episodes);
    static void displaySeasons(const std::vector<Season*>& seasons);
    static void displayAllStructure(const std::vector<Serie*>& series);
    static void watchEpisode(Episode* episode);
    static void displayError();
};

#endif // USERINTERFACE_H
