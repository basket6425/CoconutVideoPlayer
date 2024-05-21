#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "client.h"
#include <QMainWindow>
#include <QWidget>
#include <QToolButton>
#include <QGridLayout>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(const std::vector<Serie*>& series, QWidget *parent = nullptr);

private:
    void setupUi();
    void addSeriesToGrid(int numberOfSeries, QWidget *seriesWidget, QGridLayout *gridLayout);

    const std::vector<Serie*>& series;
};

#endif // MAINWINDOW_H
