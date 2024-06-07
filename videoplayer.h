#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include <QWidget>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QAudioOutput>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QTimer>
#include <vector>
#include <QEvent>
#include "episode.h"

// Classe VideoPlayer qui hérite de QWidget pour créer un lecteur vidéo personnalisé
class VideoPlayer : public QWidget {
    Q_OBJECT

public:
    // Constructeur prenant une liste d'épisodes et un parent optionnel
    explicit VideoPlayer(std::vector<Episode*> episodes,int startIndex, QWidget *parent = nullptr);

    // Destructeur
    ~VideoPlayer();

    // Méthodes publiques pour charger un épisode, démarrer, mettre en pause, et arrêter la vidéo
    void loadEpisode(const QString &url);
    void start();
    void pause();
    void stop();
    void setSize(const QSize &size);

signals:
    // Signaux émis lorsque le bouton stop est pressé ou pour naviguer entre les épisodes
    void stopPressed();
    void prevEpisode();
    void nextEpisode();

private slots:
    // Slots pour gérer les actions des boutons et les événements du lecteur
    void onPlayClicked();
    void onPauseClicked();
    void onStopClicked();
    void onFullScreenClicked();
    void onPrevClicked();
    void onNextClicked();
    void onSliderPressed();
    void onSliderMoved(int position);
    void onSliderReleased();
    void onPositionChanged(qint64 position);
    void onDurationChanged(qint64 duration);
    void onVolumeChanged(int volume);
    void onErrorOccurred(QMediaPlayer::Error error, const QString &errorString);
    void updateSlider();
    void updateButtons();
    void updateEpisodeLabel();

protected:
    // Méthodes protégées pour gérer les événements de redimensionnement et les filtres d'événements
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event) override;

private:
    // Méthodes privées pour formater le temps et contrôler l'affichage des boutons
    QString formatTime(qint64 timeMillis);
    void hideControls();
    void showControls();

    // Membres privés pour les composants multimédias et l'interface utilisateur
    QMediaPlayer *mediaPlayer;
    QVideoWidget *videoWidget;
    QAudioOutput *audioOutput;
    QPushButton *playButton;
    QPushButton *pauseButton;
    QPushButton *stopButton;
    QPushButton *fullScreenButton;
    QPushButton *prevButton;
    QPushButton *nextButton;
    QSlider *videoSlider;
    QSlider *volumeSlider;
    QLabel *totalTimeLabel;
    QLabel *currentTimeLabel;
    QLabel *episodeLabel;
    QTimer *timer;
    QTimer *hideControlsTimer;
    QVBoxLayout *layout;
    QHBoxLayout *controlLayout;
    QHBoxLayout *sliderLayout;
    QWidget *sliderContainer;
    QWidget *mouseEventWidget;
    QRect normalGeometry;
    bool sliderBeingMoved;
    std::vector<Episode*> episodes;
    int currentEpisodeIndex;
};

#endif // VIDEOPLAYER_H
