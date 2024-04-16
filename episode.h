#ifndef EPISODE_H
#define EPISODE_H

#include <string>

class Episode {
private:
    int serieId;
    std::string title;
    std::string url;
    int number;

public:
    Episode(int serieId, std::string title, std::string url,int number);
    int getSerieId() const;
    std::string getTitle() const;
    int getNumber() const;
    std::string getUrl() const;
};

#endif // EPISODE_H
