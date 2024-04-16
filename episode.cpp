#include "episode.h"

Episode::Episode(int serieId, std::string title, std::string url, int number) : serieId(serieId), title(title), url(url), number(number) {}

int Episode::getSerieId() const {
    return serieId;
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
