#include "client.h"
#include <QWidget>
#include "loadingscreen.h"
#include "mainwindow.h"
#include <QApplication>
#include <QDir>

#include <QTimer>

void setupUiWindow(QWidget* widget)
{
    widget->setMinimumSize(Client::MIN_WINDOW_WIDTH,Client::MIN_WINDOW_HEIGTH);
    widget->showMaximized();
    widget->setWindowTitle(Client::WINDOW_TITLE);
    widget->setWindowIcon(QIcon(":/images/coconut2"));
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    LoadingScreen *loadingScreen = new LoadingScreen();

    loadingScreen->show();
    setupUiWindow(loadingScreen);

    Client *client = new Client();
    client->connect();

    // Laisse l'écran de chargement puis le ferme
    QTimer::singleShot(1000, loadingScreen, [&](){

    loadingScreen->close();


    MainWindow *mw = new MainWindow(client);
    mw->show();
    setupUiWindow(mw);

    });


    return app.exec();
}

