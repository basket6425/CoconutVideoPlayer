#include "videoplayer.h"
#include "userinterface.h"
#include <QTimer>
#include <iostream>
#include <QDebug>

VideoPlayer::VideoPlayer(QWidget *parent) : QWidget(parent), sliderBeingMoved(false) {
    this->setWindowTitle("" + UserInterface::WINDOW_TITLE);
    this->setWindowIcon(QIcon(":/images/coconut2"));

    mediaPlayer = new QMediaPlayer(this);
    videoWidget = new QVideoWidget(this);
    audioOutput = new QAudioOutput(this); // Ajoutez cette ligne

    mediaPlayer->setAudioOutput(audioOutput); // Ajoutez cette ligne

    playButton = new QPushButton(this);
    pauseButton = new QPushButton(this);
    stopButton = new QPushButton(this);
    fullScreenButton = new QPushButton(this);

    // Ajouter des icônes aux boutons
    playButton->setIcon(QIcon(":/images/play"));
    pauseButton->setIcon(QIcon(":/images/pause"));
    stopButton->setIcon(QIcon(":/images/stop"));
    fullScreenButton->setIcon(QIcon(":/images/fullscreen"));

    // Forcer les boutons à être carrés
    playButton->setFixedSize(50, 50);
    pauseButton->setFixedSize(50, 50);
    stopButton->setFixedSize(50, 50);
    fullScreenButton->setFixedSize(50, 50);

    // Slider pour le fil de la vidéo
    videoSlider = new QSlider(Qt::Horizontal, this);
    videoSlider->setRange(0, 100);
    videoSlider->setFixedHeight(20); // Réduire la hauteur du slider

    // Slider pour le volume
    volumeSlider = new QSlider(Qt::Horizontal, this);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(50); // Valeur par défaut du volume
    volumeSlider->setFixedSize(100, 20); // Taille du slider de volume

    timer = new QTimer(this);
    timer->setInterval(1000);
    timer->start();
    connect(timer, &QTimer::timeout, this, &VideoPlayer::updateSlider);

    QHBoxLayout *controlLayout = new QHBoxLayout;
    controlLayout->addWidget(playButton);
    controlLayout->addWidget(pauseButton);
    controlLayout->addWidget(stopButton);
    controlLayout->addWidget(volumeSlider); // Ajouter le slider de volume au layout des contrôles
    controlLayout->addStretch(); // Pour pousser fullScreenButton à droite
    controlLayout->addWidget(fullScreenButton);

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(videoWidget);
    layout->addWidget(videoSlider);
    layout->addLayout(controlLayout);

    setLayout(layout);

    mediaPlayer->setVideoOutput(videoWidget);

    connect(playButton, &QPushButton::clicked, this, &VideoPlayer::onPlayClicked);
    connect(pauseButton, &QPushButton::clicked, this, &VideoPlayer::onPauseClicked);
    connect(stopButton, &QPushButton::clicked, this, &VideoPlayer::onStopClicked);
    connect(fullScreenButton, &QPushButton::clicked, this, &VideoPlayer::onFullScreenClicked);
    connect(videoSlider, &QSlider::sliderPressed, this, &VideoPlayer::onSliderPressed);
    connect(videoSlider, &QSlider::sliderMoved, this, &VideoPlayer::onSliderMoved);
    connect(videoSlider, &QSlider::sliderReleased, this, &VideoPlayer::onSliderReleased);
    connect(volumeSlider, &QSlider::valueChanged, this, &VideoPlayer::onVolumeChanged); // Connecter le slider de volume

    // Connecter le signal positionChanged de QMediaPlayer pour mettre à jour le slider
    connect(mediaPlayer, &QMediaPlayer::positionChanged, this, &VideoPlayer::onPositionChanged);
    connect(mediaPlayer, &QMediaPlayer::durationChanged, this, &VideoPlayer::onDurationChanged);

    // Connecter le signal errorOccurred de QMediaPlayer pour gérer les erreurs
    connect(mediaPlayer, &QMediaPlayer::errorOccurred, this, &VideoPlayer::onErrorOccurred);

    // Définir la taille minimale de la fenêtre
    setMinimumSize(800, 600);

    // Sauvegarder la géométrie normale initiale
    normalGeometry = this->geometry();
    std::cout << "init geo :" <<normalGeometry.x() << " ; " <<  normalGeometry.y();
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
        setGeometry(normalGeometry); // Restaurer la géométrie normale
        std::cout << "geo :" <<normalGeometry.x() << " ; " <<  normalGeometry.y();
    } else {
        std::cout << "geo :" <<normalGeometry.x() << " ; " <<  normalGeometry.y();
        normalGeometry = this->geometry(); // Sauvegarder la géométrie actuelle avant de passer en plein écran
        this->showFullScreen();
    }
}

void VideoPlayer::updateSlider() {
    if (mediaPlayer->duration() > 0) {
        int position = mediaPlayer->position() * videoSlider->maximum() / mediaPlayer->duration();
        videoSlider->setValue(position);
    }
}

void VideoPlayer::onSliderPressed() {
    sliderBeingMoved = true;
}

void VideoPlayer::onSliderMoved(int position) {
    if (sliderBeingMoved) {
        qint64 newPosition = static_cast<qint64>(position) * mediaPlayer->duration() / 100;
        mediaPlayer->setPosition(newPosition);
    }
}

void VideoPlayer::onSliderReleased() {
    sliderBeingMoved = false;
}

void VideoPlayer::onPositionChanged(qint64 position) {
    if (!sliderBeingMoved && mediaPlayer->duration() > 0) {
        videoSlider->setValue(static_cast<int>(position * 100 / mediaPlayer->duration()));
    }
}

void VideoPlayer::onDurationChanged(qint64 duration) {
    videoSlider->setRange(0, 100); // Le slider représente un pourcentage de la durée totale
}

void VideoPlayer::onVolumeChanged(int volume) {
    audioOutput->setVolume(volume / 100.0); // Mettre à jour le volume de l'audio
}

void VideoPlayer::onErrorOccurred(QMediaPlayer::Error error, const QString &errorString) {
    qDebug() << "Error occurred:" << error << errorString;
}


void VideoPlayer::resizeEvent(QResizeEvent *event) {
    // Sauvegarder la géométrie normale lors du redimensionnement
    if (!this->isFullScreen()) {
        normalGeometry = this->geometry();
    }
    QWidget::resizeEvent(event);
}
