#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include <QWidget>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QPushButton>
#include <QVBoxLayout>

class VideoPlayer : public QWidget {
    Q_OBJECT

public:
    explicit VideoPlayer(QWidget *parent = nullptr);
    void loadEpisode(const QString &url);
    void start();
    void pause();
    void stop();
    void setSize(const QSize &size);

private:
    QMediaPlayer *mediaPlayer;
    QVideoWidget *videoWidget;
    QPushButton *playButton;
    QPushButton *pauseButton;
    QPushButton *stopButton;

signals:
    void stopPressed();

private slots:
    void onPlayClicked();
    void onPauseClicked();
    void onStopClicked();
};

#endif // VIDEOPLAYER_H
