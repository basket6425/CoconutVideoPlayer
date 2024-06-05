#include "videoplayer.h"
#include "userinterface.h"
#include <QTimer>
#include <iostream>
#include <QDebug>
#include <QLabel>

VideoPlayer::VideoPlayer(QWidget *parent) : QWidget(parent), sliderBeingMoved(false) {
    this->setWindowTitle("" + UserInterface::WINDOW_TITLE);
    this->setWindowIcon(QIcon(":/images/coconut2"));

    mediaPlayer = new QMediaPlayer(this);
    videoWidget = new QVideoWidget(this);
    audioOutput = new QAudioOutput(this);

    mediaPlayer->setAudioOutput(audioOutput);

    playButton = new QPushButton(this);
    pauseButton = new QPushButton(this);
    stopButton = new QPushButton(this);
    fullScreenButton = new QPushButton(this);

    playButton->setIcon(QIcon(":/images/play"));
    pauseButton->setIcon(QIcon(":/images/pause"));
    stopButton->setIcon(QIcon(":/images/stop"));
    fullScreenButton->setIcon(QIcon(":/images/fullscreen"));

    playButton->setFixedSize(50, 50);
    pauseButton->setFixedSize(50, 50);
    stopButton->setFixedSize(50, 50);
    fullScreenButton->setFixedSize(50, 50);

    videoSlider = new QSlider(Qt::Horizontal, this);
    videoSlider->setRange(0, 100);
    videoSlider->setFixedHeight(20);
    videoSlider->setStyleSheet(
        "QSlider::groove:horizontal {"
        "    border: 1px solid #999999;"
        "    height: 8px;"
        "    margin: 0px;" // Réduire la marge
        "    left: 10px; right: 10px;"
        "    background: #555555;"
        "}"
        "QSlider::handle:horizontal {"
        "    background: red;"
        "    border: 1px solid black;"
        "    width: 6px;"
        "    margin: -4px 0;" // Ajuster la marge pour réduire la hauteur
        "    border-radius: 3px;"
        "}"
        "QSlider::sub-page:horizontal {"
        "    background: gray;"
        "}"
        );

    volumeSlider = new QSlider(Qt::Horizontal, this);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(50);
    volumeSlider->setFixedSize(100, 20);

    totalTimeLabel = new QLabel("00:00", this);
    currentTimeLabel = new QLabel("00:00", this);

    timer = new QTimer(this);
    timer->setInterval(500);
    timer->start();
    connect(timer, &QTimer::timeout, this, &VideoPlayer::updateSlider);

    hideControlsTimer = new QTimer(this);
    hideControlsTimer->setInterval(5000);
    connect(hideControlsTimer, &QTimer::timeout, this, &VideoPlayer::hideControls);

    controlLayout = new QHBoxLayout;
    controlLayout->addWidget(playButton);
    controlLayout->addWidget(pauseButton);
    controlLayout->addWidget(stopButton);
    controlLayout->addWidget(volumeSlider);
    controlLayout->addStretch();
    controlLayout->addWidget(fullScreenButton);

    sliderLayout = new QHBoxLayout;
    sliderLayout->addWidget(currentTimeLabel);
    sliderLayout->addWidget(videoSlider);
    sliderLayout->addWidget(totalTimeLabel);
    sliderLayout->setContentsMargins(10, 0, 10, 0);

    sliderContainer = new QWidget(this); // Conteneur pour le slider et les labels
    sliderContainer->setLayout(sliderLayout);
    sliderContainer->setFixedHeight(20); // Ajuster la hauteur du conteneur

    layout = new QVBoxLayout;
    layout->addWidget(videoWidget);
    layout->addWidget(sliderContainer); // Ajouter le conteneur du slider au layout principal
    layout->addLayout(controlLayout);
    layout->setContentsMargins(0, 0, 0, 0);

    setLayout(layout);

    mediaPlayer->setVideoOutput(videoWidget);

    connect(playButton, &QPushButton::clicked, this, &VideoPlayer::onPlayClicked);
    connect(pauseButton, &QPushButton::clicked, this, &VideoPlayer::onPauseClicked);
    connect(stopButton, &QPushButton::clicked, this, &VideoPlayer::onStopClicked);
    connect(fullScreenButton, &QPushButton::clicked, this, &VideoPlayer::onFullScreenClicked);
    connect(videoSlider, &QSlider::sliderPressed, this, &VideoPlayer::onSliderPressed);
    connect(videoSlider, &QSlider::sliderMoved, this, &VideoPlayer::onSliderMoved);
    connect(videoSlider, &QSlider::sliderReleased, this, &VideoPlayer::onSliderReleased);
    connect(volumeSlider, &QSlider::valueChanged, this, &VideoPlayer::onVolumeChanged);

    connect(mediaPlayer, &QMediaPlayer::positionChanged, this, &VideoPlayer::onPositionChanged);
    connect(mediaPlayer, &QMediaPlayer::durationChanged, this, &VideoPlayer::onDurationChanged);
    connect(mediaPlayer, &QMediaPlayer::errorOccurred, this, &VideoPlayer::onErrorOccurred);

    setMinimumSize(800, 600);
    normalGeometry = this->geometry();

    mouseEventWidget = new QWidget(videoWidget);
    mouseEventWidget->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    mouseEventWidget->setGeometry(videoWidget->rect());
    mouseEventWidget->setMouseTracking(true);
    mouseEventWidget->installEventFilter(this);
    mouseEventWidget->setStyleSheet("background: transparent;");
}

VideoPlayer::~VideoPlayer() {
    if (timer) {
        timer->stop();
        timer->deleteLater();
    }

    if (mediaPlayer) {
        mediaPlayer->stop();
        mediaPlayer->deleteLater();
    }

    if (videoWidget) {
        videoWidget->deleteLater();
    }

    if (audioOutput) {
        audioOutput->deleteLater();
    }

    playButton->deleteLater();
    pauseButton->deleteLater();
    stopButton->deleteLater();
    fullScreenButton->deleteLater();
    videoSlider->deleteLater();
    volumeSlider->deleteLater();
    hideControlsTimer->deleteLater();
    totalTimeLabel->deleteLater();
    currentTimeLabel->deleteLater();

    if (mouseEventWidget) {
        mouseEventWidget->deleteLater();
    }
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

void VideoPlayer::onFullScreenClicked() {
    if (this->isFullScreen()) {
        this->showNormal();
        setGeometry(normalGeometry);
        showControls();
        mouseEventWidget->setGeometry(videoWidget->rect());
    } else {
        normalGeometry = this->geometry();
        this->showFullScreen();
        hideControls();
        mouseEventWidget->setGeometry(videoWidget->rect());
    }
}

void VideoPlayer::updateSlider() {
    if (mediaPlayer->duration() > 0) {
        int position = mediaPlayer->position() * videoSlider->maximum() / mediaPlayer->duration();
        videoSlider->setValue(position);
        currentTimeLabel->setText(formatTime(mediaPlayer->position()));
    }
}

void VideoPlayer::onSliderPressed() {
    sliderBeingMoved = true;
}

void VideoPlayer::onSliderMoved(int position) {
    if (sliderBeingMoved) {
        qint64 newPosition = static_cast<qint64>(position) * mediaPlayer->duration() / 100;
        mediaPlayer->setPosition(newPosition);
        currentTimeLabel->setText(formatTime(newPosition));
    }
}

void VideoPlayer::onSliderReleased() {
    sliderBeingMoved = false;
}

void VideoPlayer::onPositionChanged(qint64 position) {
    if (!sliderBeingMoved && mediaPlayer->duration() > 0) {
        videoSlider->setValue(static_cast<int>(position * 100 / mediaPlayer->duration()));
        currentTimeLabel->setText(formatTime(position));
    }
}

void VideoPlayer::onDurationChanged(qint64 duration) {
    videoSlider->setRange(0, 100);
    totalTimeLabel->setText(formatTime(duration));
}

void VideoPlayer::onVolumeChanged(int volume) {
    audioOutput->setVolume(volume / 100.0);
}

void VideoPlayer::onErrorOccurred(QMediaPlayer::Error error, const QString &errorString) {
    qDebug() << "Error occurred:" << error << errorString;
}

void VideoPlayer::resizeEvent(QResizeEvent *event) {
    if (!this->isFullScreen()) {
        normalGeometry = this->geometry();
    }
    mouseEventWidget->setGeometry(videoWidget->rect());
    QWidget::resizeEvent(event);
}

void VideoPlayer::hideControls() {
    playButton->hide();
    pauseButton->hide();
    stopButton->hide();
    fullScreenButton->hide();
    videoSlider->hide();
    volumeSlider->hide();
    totalTimeLabel->hide();
    currentTimeLabel->hide();
    sliderContainer->hide(); // Masquer le conteneur du slider
}

void VideoPlayer::showControls() {
    playButton->show();
    pauseButton->show();
    stopButton->show();
    fullScreenButton->show();
    videoSlider->show();
    volumeSlider->show();
    totalTimeLabel->show();
    currentTimeLabel->show();
    sliderContainer->show(); // Afficher le conteneur du slider
}

bool VideoPlayer::eventFilter(QObject *obj, QEvent *event) {
    if (obj == mouseEventWidget && event->type() == QEvent::MouseMove) {
        showControls();
        hideControlsTimer->start();
        return true;
    }
    return QWidget::eventFilter(obj, event);
}

QString VideoPlayer::formatTime(qint64 timeMillis) {
    int seconds = (timeMillis / 1000) % 60;
    int minutes = (timeMillis / 60000) % 60;
    int hours = (timeMillis / 3600000);

    if (hours > 0) {
        return QString("%1:%2:%3")
            .arg(hours, 2, 10, QLatin1Char('0'))
            .arg(minutes, 2, 10, QLatin1Char('0'))
            .arg(seconds, 2, 10, QLatin1Char('0'));
    } else {
        return QString("%1:%2")
            .arg(minutes, 2, 10, QLatin1Char('0'))
            .arg(seconds, 2, 10, QLatin1Char('0'));
    }
}
