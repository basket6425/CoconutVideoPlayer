#ifndef CLIENT_H
#define CLIENT_H

#include <vector>
#include "serie.h"

class Client {
private:
    bool connected;
    std::vector<Serie*> series;
    std::string urlConnect;
    void localMedia();

public:
    Client();
    ~Client();
    void connect();
    void disconnect();
    const std::vector<Serie*>& getSeries();
    std::string isConnected();
    void loadSeries();
    Serie* getSerieById(int id);
};
#endif // CLIENT_H
