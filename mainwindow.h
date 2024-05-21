#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "client.h"
#include <QMainWindow>
#include <QWidget>
#include <QToolButton>
#include <QScrollArea>
#include <QGridLayout>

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

    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    QScrollArea *scrollArea;
    QWidget *seriesWidget;
    QGridLayout *gridLayout;

    const std::vector<Serie*>& series;
};

#endif // MAINWINDOW_H
