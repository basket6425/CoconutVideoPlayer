#ifndef LOADINGSCREEN_H
#define LOADINGSCREEN_H

#include <QWidget>
#include <QLabel>
#include <QMovie>

class LoadingScreen : public QWidget {
    Q_OBJECT

public:
    explicit LoadingScreen(QWidget *parent = nullptr);

private:
    QLabel *welcomeLabel;
    QLabel *loadingGifLabel;
    QMovie *loadingGif;
};

#endif // LOADINGSCREEN_H
