#ifndef EPISODE_H
#define EPISODE_H

#include <string>

class Episode {
private:
    int seasonNumber;
    std::string title;
    std::string url;
    int number;

public:
    Episode(int seasonNumber, std::string title, std::string url,int number);
    int getSeasonNumber() const;
    std::string getTitle() const;
    int getNumber() const;
    std::string getUrl() const;
};

#endif // EPISODE_H
