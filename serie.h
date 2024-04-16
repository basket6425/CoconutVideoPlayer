#ifndef SERIE_H
#define SERIE_H

#include <string>
#include <vector>
#include "episode.h"

class Serie {
private:
    int id;
    std::string name;
    std::string url;
    std::vector<Episode*> episodes;

public:
    Serie(int id, std::string name, std::string url);
    ~Serie();
    int getId() const;
    std::string getName() const;
    std::string getUrl() const;
    const std::vector<Episode*>& getEpisodes() const;
    void loadEpisodes();
};

#endif // SERIE_H
