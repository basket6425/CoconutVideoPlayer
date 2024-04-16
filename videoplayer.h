#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include <string>

class VideoPlayer {
public:
    static void loadEpisode(std::string url);
    static void start();
    static void pause();
    static void stop();
};

#endif // VIDEOPLAYER_H
