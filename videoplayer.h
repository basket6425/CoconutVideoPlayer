#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include <QWidget>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QSlider>
#include <QTimer>
#include <QAudioOutput> // Ajoutez cette ligne

class VideoPlayer : public QWidget {
    Q_OBJECT

public:
    explicit VideoPlayer(QWidget *parent = nullptr);
    ~VideoPlayer();
    void loadEpisode(const QString &url);
    void start();
    void pause();
    void stop();
    void setSize(const QSize &size);

protected:
    void resizeEvent(QResizeEvent *event) override; // Ajoutez cette ligne

private:
    QMediaPlayer *mediaPlayer;
    QVideoWidget *videoWidget;
    QAudioOutput *audioOutput; // Ajoutez ceci
    QPushButton *playButton;
    QPushButton *pauseButton;
    QPushButton *stopButton;
    QPushButton *fullScreenButton;
    QSlider *videoSlider;
    QSlider *volumeSlider; // Ajoutez ceci
    QTimer *timer;
    bool sliderBeingMoved;
    QRect normalGeometry; // Ajoutez cette ligne

signals:
    void stopPressed();

private slots:
    void onPlayClicked();
    void onPauseClicked();
    void onStopClicked();
    void onFullScreenClicked();
    void updateSlider();
    void onSliderPressed();
    void onSliderMoved(int position);
    void onSliderReleased();
    void onPositionChanged(qint64 position);
    void onDurationChanged(qint64 duration);
    void onVolumeChanged(int volume); // Ajoutez ceci
    void onErrorOccurred(QMediaPlayer::Error error, const QString &errorString); // Ajoutez ceci

};

#endif // VIDEOPLAYER_H
