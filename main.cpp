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
    UserInterface::displayAllStructure(client->getSeries());
    //std::cout << client->getSeries().back()->getName() << std::endl;
    //std::cout << client->getSeries().back()->getEpisodes().back() << std::endl;



    return a.exec();
}
