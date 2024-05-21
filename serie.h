#ifndef SERIE_H
#define SERIE_H

#include <string>
#include <vector>
#include "season.h"

class Serie {
private:
    int id;
    std::string name;
    std::string url;
    std::vector<Season*> seasons;
    std::string coverImageUrl;
    int numberSeasons;

public:
    Serie(int id, std::string name, std::string url, std::string coverImageUrl);
    ~Serie();
    int getId() const;
    std::string getName() const;
    std::string getUrl() const;
    const std::vector<Season*>& getSeasons() const;
    int getNumberSeasons() const;
    std::string getCoverImageUrl() const;
    void loadSeasons();
};

#endif // SERIE_H
