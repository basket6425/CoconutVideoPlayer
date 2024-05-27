#include "client.h"
#include "userinterface.h"
#include "videoplayer.h"

#include <iostream>
#include <QApplication>
#include <QDir>

#include <QTimer>

void setupUiWindow(QWidget* widget)
{
    widget->setMinimumSize(UserInterface::MIN_WINDOW_WIDTH,UserInterface::MIN_WINDOW_HEIGTH);
    widget->showMaximized();
    widget->setWindowTitle(UserInterface::WINDOW_TITLE);
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    //A paramétrer la fenêtre lors de l'appel dans UserInterface
    LoadingScreen *loadingScreen = new LoadingScreen();

    loadingScreen->show();
    setupUiWindow(loadingScreen);

    Client *client = new Client();
    client->connect();
    std::cout << client->isConnected() << std::endl;
    //UserInterface::displayAllStructure(client->getSeries());

    std::unique_ptr<UserInterface> ui(new UserInterface());

    QTimer::singleShot(500, loadingScreen, [&](){
    // Logique pour fermer l'écran de chargement et montrer la fenêtre principale
    loadingScreen->close();



    MainWindow *mw = new MainWindow(client->getSeries());
    mw->show();
    setupUiWindow(mw);
    ui->displaySeries(client->getSeries(), mw);

    });


    /*
    VideoPlayer *vp = new VideoPlayer();
    vp->show();
    vp->loadEpisode("D:/FinDeuxieme/Projet_P2_SP/Ressources/Serie/Dexter/Saison 1/1_test.mp4");
    vp->start();
*/

    return app.exec();
}

