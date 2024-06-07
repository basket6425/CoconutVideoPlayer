#include "videoplayer.h"
#include "client.h"
#include <QTimer>
#include <QDebug>
#include <QLabel>

// Constructeur de la classe VideoPlayer
// Initialise l'interface utilisateur et les composants multimédias
VideoPlayer::VideoPlayer(std::vector<Episode*> episodes,int startIndex, QWidget *parent)
    : QWidget(parent), sliderBeingMoved(false),episodes(episodes), currentEpisodeIndex(startIndex) {
    // Définir le titre et l'icône de la fenêtre
    this->setWindowTitle(Client::WINDOW_TITLE);
    this->setWindowIcon(QIcon(":/images/coconut2"));

    // Initialiser les composants multimédias
    mediaPlayer = new QMediaPlayer(this);
    videoWidget = new QVideoWidget(this);
    audioOutput = new QAudioOutput(this);

    mediaPlayer->setAudioOutput(audioOutput);

    // Initialiser les boutons de contrôle
    playButton = new QPushButton(this);
    pauseButton = new QPushButton(this);
    stopButton = new QPushButton(this);
    fullScreenButton = new QPushButton(this);
    prevButton = new QPushButton(this);
    nextButton = new QPushButton(this);

    // Définir les icônes des boutons
    playButton->setIcon(QIcon(":/images/play"));
    pauseButton->setIcon(QIcon(":/images/pause"));
    stopButton->setIcon(QIcon(":/images/stop"));
    fullScreenButton->setIcon(QIcon(":/images/fullscreen"));
    prevButton->setIcon(QIcon(":/images/prev"));
    nextButton->setIcon(QIcon(":/images/next"));

    // Définir la taille fixe des boutons
    playButton->setFixedSize(50, 50);
    pauseButton->setFixedSize(50, 50);
    stopButton->setFixedSize(50, 50);
    fullScreenButton->setFixedSize(50, 50);
    prevButton->setFixedSize(50, 50);
    nextButton->setFixedSize(50, 50);

    // Initialiser le slider de la vidéo
    videoSlider = new QSlider(Qt::Horizontal, this);
    videoSlider->setRange(0, 100);
    videoSlider->setFixedHeight(20);
    videoSlider->setStyleSheet(
        "QSlider::groove:horizontal {"
        "    border: 1px solid #999999;"
        "    height: 8px;"
        "    margin: 0px;"
        "    left: 10px; right: 10px;"
        "    background: #555555;"
        "}"
        "QSlider::handle:horizontal {"
        "    background: red;"
        "    width: 15px;"
        "    margin: -4px 0;"
        "    border-radius: 3px;"
        "}"
        "QSlider::sub-page:horizontal {"
        "    background: gray;"
        "}"
        );

    // Initialiser le slider de volume
    volumeSlider = new QSlider(Qt::Horizontal, this);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(50);
    volumeSlider->setFixedSize(100, 20);

    // Initialiser les labels de temps
    totalTimeLabel = new QLabel("00:00", this);
    currentTimeLabel = new QLabel("00:00", this);

    // Initialiser le label d'épisode
    episodeLabel = new QLabel(QString("Épisode %1").arg(currentEpisodeIndex + 1), this);
    episodeLabel->setAlignment(Qt::AlignCenter);
    QFont font = episodeLabel->font();
    font.setPointSize(12);
    font.setItalic(true);
    episodeLabel->setFont(font);

    // Initialiser les timers
    timer = new QTimer(this);
    timer->setInterval(500);
    timer->start();
    connect(timer, &QTimer::timeout, this, &VideoPlayer::updateSlider);

    hideControlsTimer = new QTimer(this);
    hideControlsTimer->setInterval(6000); // Temps que prend le menu à disparaître quand la souris ne bouge plus
    connect(hideControlsTimer, &QTimer::timeout, this, &VideoPlayer::hideControls);

    // Disposer les contrôles dans des layouts
    controlLayout = new QHBoxLayout;
    controlLayout->addWidget(prevButton);
    controlLayout->addWidget(nextButton);
    controlLayout->addStretch(1);
    controlLayout->addWidget(episodeLabel);
    controlLayout->addStretch(10);
    controlLayout->addWidget(playButton);
    controlLayout->addWidget(pauseButton);
    controlLayout->addWidget(stopButton);
    controlLayout->addStretch(10);
    controlLayout->addWidget(volumeSlider);
    controlLayout->addStretch(1);
    controlLayout->addWidget(fullScreenButton);

    sliderLayout = new QHBoxLayout;
    sliderLayout->addWidget(currentTimeLabel);
    sliderLayout->addWidget(videoSlider);
    sliderLayout->addWidget(totalTimeLabel);
    sliderLayout->setContentsMargins(10, 0, 10, 0);

    // Ajouter le slider et les labels dans un conteneur
    sliderContainer = new QWidget(this);
    sliderContainer->setLayout(sliderLayout);
    sliderContainer->setFixedHeight(20);

    // Disposer les layouts dans le layout principal
    layout = new QVBoxLayout;
    layout->addWidget(videoWidget);
    layout->addWidget(sliderContainer);
    layout->addLayout(controlLayout);
    layout->setContentsMargins(0, 0, 0, 0);

    setLayout(layout);

    mediaPlayer->setVideoOutput(videoWidget);

    // Connecter les signaux et les slots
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

    // Connecter les boutons précédent et suivant
    connect(prevButton, &QPushButton::clicked, this, &VideoPlayer::onPrevClicked);
    connect(nextButton, &QPushButton::clicked, this, &VideoPlayer::onNextClicked);

    setMinimumSize(800, 600);
    normalGeometry = this->geometry();

    // Widget transparent pour capturer les événements de la souris
    mouseEventWidget = new QWidget(videoWidget);
    mouseEventWidget->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    mouseEventWidget->setGeometry(videoWidget->rect());
    mouseEventWidget->setMouseTracking(true);
    mouseEventWidget->installEventFilter(this);
    mouseEventWidget->setStyleSheet("background: transparent;");

    // Charger le premier épisode
    if (!episodes.empty()) {
        loadEpisode(QString::fromStdString(episodes[currentEpisodeIndex]->getUrl()));
        updateButtons();
    }
}

// Destructeur de la classe VideoPlayer
// Libère les ressources allouées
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
    prevButton->deleteLater();
    nextButton->deleteLater();
    videoSlider->deleteLater();
    volumeSlider->deleteLater();
    hideControlsTimer->deleteLater();
    totalTimeLabel->deleteLater();
    currentTimeLabel->deleteLater();
    episodeLabel->deleteLater();

    if (mouseEventWidget) {
        mouseEventWidget->deleteLater();
    }
}

// Charge un épisode à partir d'un fichier local
void VideoPlayer::loadEpisode(const QString &url) {
    mediaPlayer->setSource(QUrl::fromLocalFile(url));
    start();
    updateEpisodeLabel();
}

// Démarre la lecture de la vidéo
void VideoPlayer::start() {
    mediaPlayer->play();
}

// Met en pause la lecture de la vidéo
void VideoPlayer::pause() {
    mediaPlayer->pause();
}

// Arrête la lecture de la vidéo
void VideoPlayer::stop() {
    mediaPlayer->stop();
}

// Redimensionne la fenêtre du lecteur
void VideoPlayer::setSize(const QSize &size) {
    this->resize(size);
}

// Slot appelé lorsque le bouton play est cliqué
void VideoPlayer::onPlayClicked() {
    start();
}

// Slot appelé lorsque le bouton pause est cliqué
void VideoPlayer::onPauseClicked() {
    pause();
}

// Slot appelé lorsque le bouton stop est cliqué
void VideoPlayer::onStopClicked() {
    emit stopPressed();
    stop();
}

// Slot appelé lorsque le bouton plein écran est cliqué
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

// Slot appelé lorsque le bouton précédent est cliqué
void VideoPlayer::onPrevClicked() {
    if (currentEpisodeIndex > 0) {
        --currentEpisodeIndex;
        loadEpisode(QString::fromStdString(episodes[currentEpisodeIndex]->getUrl()));
        updateButtons();
        updateEpisodeLabel(); // Mettre à jour le label d'épisode
    }
}

// Slot appelé lorsque le bouton suivant est cliqué
void VideoPlayer::onNextClicked() {
    if (currentEpisodeIndex < episodes.size() - 1) {
        ++currentEpisodeIndex;
        loadEpisode(QString::fromStdString(episodes[currentEpisodeIndex]->getUrl()));
        updateButtons();
        updateEpisodeLabel(); // Mettre à jour le label d'épisode
    }
}

// Met à jour la position du slider en fonction de la position de la vidéo
void VideoPlayer::updateSlider() {
    if (mediaPlayer->duration() > 0) {
        int position = mediaPlayer->position() * videoSlider->maximum() / mediaPlayer->duration();
        videoSlider->setValue(position);
        currentTimeLabel->setText(formatTime(mediaPlayer->position()));
    }
}

// Slot appelé lorsque le slider est pressé
void VideoPlayer::onSliderPressed() {
    sliderBeingMoved = true;
}

// Slot appelé lorsque le slider est déplacé
void VideoPlayer::onSliderMoved(int position) {
    if (sliderBeingMoved) {
        qint64 newPosition = static_cast<qint64>(position) * mediaPlayer->duration() / 100;
        mediaPlayer->setPosition(newPosition);
        currentTimeLabel->setText(formatTime(newPosition));
    }
}

// Slot appelé lorsque le slider est relâché
void VideoPlayer::onSliderReleased() {
    sliderBeingMoved = false;
}

// Slot appelé lorsque la position de la vidéo change
void VideoPlayer::onPositionChanged(qint64 position) {
    if (!sliderBeingMoved && mediaPlayer->duration() > 0) {
        videoSlider->setValue(static_cast<int>(position * 100 / mediaPlayer->duration()));
        currentTimeLabel->setText(formatTime(position));
    }
}

// Slot appelé lorsque la durée de la vidéo change
void VideoPlayer::onDurationChanged(qint64 duration) {
    videoSlider->setRange(0, 100);
    totalTimeLabel->setText(formatTime(duration));
}

// Slot appelé lorsque le volume change
void VideoPlayer::onVolumeChanged(int volume) {
    audioOutput->setVolume(volume / 100.0);
}

// Slot appelé lorsqu'une erreur se produit
void VideoPlayer::onErrorOccurred(QMediaPlayer::Error error, const QString &errorString) {
    qDebug() << "Error occurred:" << error << errorString;
}

// Gestionnaire d'événement pour le redimensionnement de la fenêtre
void VideoPlayer::resizeEvent(QResizeEvent *event) {
    if (!this->isFullScreen()) {
        normalGeometry = this->geometry();
    }
    mouseEventWidget->setGeometry(videoWidget->rect());
    QWidget::resizeEvent(event);
}

// Cache les contrôles de la vidéo
void VideoPlayer::hideControls() {
    playButton->hide();
    pauseButton->hide();
    stopButton->hide();
    fullScreenButton->hide();
    prevButton->hide();
    nextButton->hide();
    videoSlider->hide();
    volumeSlider->hide();
    totalTimeLabel->hide();
    currentTimeLabel->hide();
    sliderContainer->hide();
    episodeLabel->hide();
}

// Affiche les contrôles de la vidéo
void VideoPlayer::showControls() {
    playButton->show();
    pauseButton->show();
    stopButton->show();
    fullScreenButton->show();
    prevButton->show();
    nextButton->show();
    videoSlider->show();
    volumeSlider->show();
    totalTimeLabel->show();
    currentTimeLabel->show();
    sliderContainer->show();
    episodeLabel->show();
}

// Met à jour l'état des boutons précédent et suivant
void VideoPlayer::updateButtons() {
    prevButton->setEnabled(currentEpisodeIndex > 0);
    nextButton->setEnabled(currentEpisodeIndex < episodes.size() - 1);
}

// Met à jour le label d'épisode
void VideoPlayer::updateEpisodeLabel() {
    episodeLabel->setText(QString("Épisode %1").arg(currentEpisodeIndex + 1));
}

// Filtre les événements pour le widget de capture de la souris
bool VideoPlayer::eventFilter(QObject *obj, QEvent *event) {
    if (obj == mouseEventWidget && event->type() == QEvent::MouseMove) {
        showControls();
        hideControlsTimer->start();
        return true;
    }
    return QWidget::eventFilter(obj, event);
}

// Formate le temps en millisecondes en une chaîne de caractères HH:MM:SS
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
