#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include <QWidget>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QAudioOutput>
#include <QPushButton>
#include <QSlider>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTimer>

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

signals:
    void stopPressed();

protected:
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void onPlayClicked();
    void onPauseClicked();
    void onStopClicked();
    void onFullScreenClicked();
    void onSliderPressed();
    void onSliderMoved(int position);
    void onSliderReleased();
    void onPositionChanged(qint64 position);
    void onDurationChanged(qint64 duration);
    void onVolumeChanged(int volume);
    void onErrorOccurred(QMediaPlayer::Error error, const QString &errorString);
    void updateSlider();

private:
    void hideControls();
    void showControls();
    QString formatTime(qint64 timeMillis);

    QMediaPlayer *mediaPlayer;
    QVideoWidget *videoWidget;
    QAudioOutput *audioOutput;
    QPushButton *playButton;
    QPushButton *pauseButton;
    QPushButton *stopButton;
    QPushButton *fullScreenButton;
    QSlider *videoSlider;
    QSlider *volumeSlider;
    QLabel *totalTimeLabel;
    QLabel *currentTimeLabel;
    QVBoxLayout *layout;
    QHBoxLayout *controlLayout;
    QHBoxLayout *sliderLayout;
    QWidget *sliderContainer;
    QTimer *timer;
    QTimer *hideControlsTimer;
    QWidget *mouseEventWidget;
    bool sliderBeingMoved;
    QRect normalGeometry;
};

#endif // VIDEOPLAYER_H
