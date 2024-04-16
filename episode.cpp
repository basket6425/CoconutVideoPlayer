#include "episode.h"

Episode::Episode(int seasonNumber, std::string title, std::string url, int number) : seasonNumber(seasonNumber), title(title), url(url), number(number) {}

int Episode::getSeasonNumber() const {
    return seasonNumber;
}

std::string Episode::getTitle() const {
    return title;
}

int Episode::getNumber() const {
    return number;
}

std::string Episode::getUrl() const{
    return url;
}
