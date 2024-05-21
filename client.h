#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QString>
#include <vector>
#include "serie.h"

class Client : public QObject {
    Q_OBJECT

public:
    Client();
    ~Client();

    void connect();
    void disconnect();
    bool isConnected();
    std::string isConnected_String();
    const std::vector<Serie*>& getSeries();
    Serie* getSerieById(int id);


private:
    void loadSeries();
    void localMedia();
    std::string urlConnect;
    std::vector<Serie*> series;
    int connected;
};

#endif // CLIENT_H
