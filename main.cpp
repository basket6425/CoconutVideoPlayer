#include "mainwindow.h"
#include "client.h"
#include "userinterface.h"

#include <iostream>
#include <QApplication>
#include <QDir>

#include "loadingscreen.h"
#include <QTimer>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Client *client = new Client();
    client->connect();
    std::cout << client->isConnected() << std::endl;
    UserInterface::displayAllStructure(client->getSeries());
    //std::cout << client->getSeries().back()->getName() << std::endl;
    //std::cout << client->getSeries().back()->getEpisodes().back() << std::endl;

    //LoadingScreen *loadingScreen = new LoadingScreen();
    //loadingScreen->show();

    //QTimer::singleShot(20000, loadingScreen, [&](){
        // Logique pour fermer l'écran de chargement et montrer la fenêtre principale
        //loadingScreen->close();
        //MainWindow *mainWindow = new MainWindow();
        //mainWindow->show();
    //});

    std::unique_ptr<UserInterface> ui(new UserInterface());
    QWidget* actualWidget = ui->showLoadingScreen();
    actualWidget->setMinimumSize(UserInterface::MIN_WINDOW_WIDTH,UserInterface::MIN_WINDOW_HEIGTH);
    actualWidget->showMaximized();
    actualWidget->setWindowTitle(UserInterface::WINDOW_TITLE);

    return app.exec();
}
