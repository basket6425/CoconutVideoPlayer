#ifndef SEASON_H
#define SEASON_H

#include <string>
#include <vector>
#include "episode.h"

class Season {
private:
    int serieId;
    std::string serieName;
    int number;
    std::string name;
    std::string url;
    std::vector<Episode*> episodes;

public:
    Season(int serieId, std::string serieName, int number, std::string name, std::string url);
    ~Season();
    void loadEpisodes();
    int getSerieId() const;
    std::string getSerieName() const;
    int getNumber() const;
    std::string getName() const;
    std::string getUrl() const;
    const std::vector<Episode*>& getEpisodes() const;
    int getNumberEpisodes() const;
};
#endif // SEASON_H
