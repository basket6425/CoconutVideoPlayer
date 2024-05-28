#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "client.h"
#include <QMainWindow>
#include <QWidget>
#include <QToolButton>
#include <QScrollArea>
#include <QGridLayout>
#include <QStackedWidget>
#include "videoplayer.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(const std::vector<Serie*>& series, QWidget *parent = nullptr);

private slots:
    void backToHome();
    void showSeasons(const Serie* serie);
    void showEpisodes(const Season* season);

private:
    void setupUi();
    void addSeriesToGrid(int numberOfSeries, QWidget *seriesWidget, QGridLayout *gridLayout);
    void addSeasonsToGrid(const Serie* serie, QWidget *parentWidget, QGridLayout *gridLayout);
    void addEpisodesToGrid(const Season* season, QWidget *parentWidget, QGridLayout *gridLayout);
    void clearGrid(QGridLayout *gridLayout);
    void backToMainWindow();
    Serie* findSerieById(int id);

    QStackedWidget *stackedWidget; // Pour gérer les différentes interfaces
    QWidget *mainInterface;
    QWidget *videoInterface;

    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    QScrollArea *scrollArea;
    QWidget *seriesWidget;
    QGridLayout *gridLayout;
    QRect savedGeometry; // Pour stocker la géométrie de la fenêtre

    const std::vector<Serie*>& series;

    VideoPlayer *videoPlayer;
};

#endif // MAINWINDOW_H
