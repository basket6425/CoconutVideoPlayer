#include "videoplayer.h"

VideoPlayer::VideoPlayer(QWidget *parent) : QWidget(parent) {
    mediaPlayer = new QMediaPlayer(this);
    videoWidget = new QVideoWidget(this);

    playButton = new QPushButton("Play", this);
    pauseButton = new QPushButton("Pause", this);
    stopButton = new QPushButton("Stop", this);

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(videoWidget);
    layout->addWidget(playButton);
    layout->addWidget(pauseButton);
    layout->addWidget(stopButton);

    setLayout(layout);

    mediaPlayer->setVideoOutput(videoWidget);

    connect(playButton, &QPushButton::clicked, this, &VideoPlayer::onPlayClicked);
    connect(pauseButton, &QPushButton::clicked, this, &VideoPlayer::onPauseClicked);
    connect(stopButton, &QPushButton::clicked, this, &VideoPlayer::onStopClicked);
}

void VideoPlayer::loadEpisode(const QString &url) {
    mediaPlayer->setSource(QUrl::fromLocalFile(url));
}

void VideoPlayer::start() {
    mediaPlayer->play();
}

void VideoPlayer::pause() {
    mediaPlayer->pause();
}

void VideoPlayer::stop() {
    mediaPlayer->stop();
}

void VideoPlayer::setSize(const QSize &size) {
    this->resize(size);
}

void VideoPlayer::onPlayClicked() {
    start();
}

void VideoPlayer::onPauseClicked() {
    pause();
}

void VideoPlayer::onStopClicked() {
    emit stopPressed();
    stop();
}
