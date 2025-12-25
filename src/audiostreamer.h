#ifndef AUDIOSTREAMER_H
#define AUDIOSTREAMER_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>
#include <QString>

class AudioStreamer : public QObject {
    Q_OBJECT

public:
    explicit AudioStreamer(QObject* parent = nullptr);
    ~AudioStreamer();

    void play(const QString& url);
    void stop();
    void setVolume(int volume); 
    int getVolume() const;
    bool isPlaying() const;
    QString getCurrentUrl() const;

signals:
    void playbackStarted(const QString& stationName);
    void playbackStopped();
    void errorOccurred(const QString& error);
    void metadataChanged(const QString& metadata);
    void reconnecting();

private slots:
    void onPlaybackStateChanged(QMediaPlayer::PlaybackState state);
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);
    void onErrorOccurred(QMediaPlayer::Error error, const QString& errorString);
    void onMetadataChanged();
    void attemptReconnect();

private:
    QMediaPlayer* player;
    QAudioOutput* audioOutput;
    QString currentUrl;
    QTimer* reconnectTimer;
    int reconnectAttempts;
    static const int MAX_RECONNECT_ATTEMPTS = 5;
    bool wasPlaying;
};

#endif 
