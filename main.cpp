#include "mainwindow.h"
#include "client.h"
#include "userinterface.h"

#include <iostream>
#include <QApplication>
#include <QDir>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    //w.show();

    Client *client = new Client();
    client->connect();
    std::cout << client->isConnected() << std::endl;
    UserInterface::displaySeries(client->getSeries());
    //std::cout << client->getSeries().back()->getName() << std::endl;
    //std::cout << client->getSeries().back()->getEpisodes().back() << std::endl;
    UserInterface::displayEpisodes(client->getSeries().back()->getEpisodes());

    // Récupérez la série par son ID
    int serieId = 9;
    Serie* serie = client->getSerieById(serieId);
    if (serie) {
        // Affichez les épisodes de la série
        UserInterface::displayEpisodes(serie->getEpisodes());
    } else {
        std::cout << "Aucune série trouvée avec l'ID " << serieId << std::endl;
    }

    return a.exec();
}
