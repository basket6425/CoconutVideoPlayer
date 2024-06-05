#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QString>
#include <vector>
#include "serie.h"
#include <QFile>

static QFile logFile("log.txt");

class Client : public QObject {
    Q_OBJECT

public:
    Client();

    void connect();
    void disconnect();
    bool isConnected();
    std::string isConnected_String();
    const std::vector<Serie*>& getSeries();
    Serie* getSerieById(int id);
    std::string urlConnect;

public slots:
    void refresh(std::string url);


private:
    void loadSeries();
    void localMedia();
    std::vector<Serie*> series;
    int connected;
};

#endif // CLIENT_H
