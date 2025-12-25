#include "audiostreamer.h"
#include <QMediaMetaData>
#include <QDebug>

AudioStreamer::AudioStreamer(QObject* parent)
    : QObject(parent)
    , reconnectAttempts(0)
    , wasPlaying(false)
{
    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    
    reconnectTimer = new QTimer(this);
    reconnectTimer->setSingleShot(true);
    
    connect(player, &QMediaPlayer::playbackStateChanged,
            this, &AudioStreamer::onPlaybackStateChanged);
    connect(player, &QMediaPlayer::mediaStatusChanged,
            this, &AudioStreamer::onMediaStatusChanged);
    connect(player, &QMediaPlayer::errorOccurred,
            this, &AudioStreamer::onErrorOccurred);
    connect(player, &QMediaPlayer::metaDataChanged,
            this, &AudioStreamer::onMetadataChanged);
    connect(reconnectTimer, &QTimer::timeout,
            this, &AudioStreamer::attemptReconnect);
}

AudioStreamer::~AudioStreamer() {
    stop();
}

void AudioStreamer::play(const QString& url) {
    if (url.isEmpty()) {
        qWarning() << "Cannot play empty URL";
        return;
    }
    
    currentUrl = url;
    reconnectAttempts = 0;
    
    qDebug() << "Playing stream:" << url;
    player->setSource(QUrl(url));
    player->play();
}

void AudioStreamer::stop() {
    reconnectTimer->stop();
    currentUrl.clear();
    player->stop();
    emit playbackStopped();
}

void AudioStreamer::setVolume(int volume) {
    float normalizedVolume = qBound(0, volume, 100) / 100.0f;
    audioOutput->setVolume(normalizedVolume);
}

int AudioStreamer::getVolume() const {
    return static_cast<int>(audioOutput->volume() * 100);
}

bool AudioStreamer::isPlaying() const {
    return player->playbackState() == QMediaPlayer::PlayingState;
}

QString AudioStreamer::getCurrentUrl() const {
    return currentUrl;
}

void AudioStreamer::onPlaybackStateChanged(QMediaPlayer::PlaybackState state) {
    qDebug() << "Playback state changed:" << state;
    
    if (state == QMediaPlayer::PlayingState) {
        reconnectAttempts = 0;
        wasPlaying = true;
        emit playbackStarted(currentUrl);
    } else if (state == QMediaPlayer::StoppedState) {
        if (wasPlaying && !currentUrl.isEmpty()) {
            qWarning() << "Unexpected playback stop";
        }
        wasPlaying = false;
    }
}

void AudioStreamer::onMediaStatusChanged(QMediaPlayer::MediaStatus status) {
    qDebug() << "Media status changed:" << status;
    
    if (status == QMediaPlayer::InvalidMedia || status == QMediaPlayer::EndOfMedia) {
        if (!currentUrl.isEmpty() && reconnectAttempts < MAX_RECONNECT_ATTEMPTS) {
            qDebug() << "Stream ended unexpectedly, attempting reconnect";
            reconnectTimer->start(3000);
        }
    }
}

void AudioStreamer::onErrorOccurred(QMediaPlayer::Error error, const QString& errorString) {
    qWarning() << "Media player error:" << error << errorString;
    
    QString errorMsg = "Playback error: " + errorString;
    emit errorOccurred(errorMsg);
    
    if (!currentUrl.isEmpty() && reconnectAttempts < MAX_RECONNECT_ATTEMPTS) {
        reconnectTimer->start(3000);
    }
}

void AudioStreamer::onMetadataChanged() {
    QString title = player->metaData().value(QMediaMetaData::Title).toString();
    QString artist = player->metaData().value(QMediaMetaData::ContributingArtist).toString();
    
    QString metadata;
    if (!artist.isEmpty() && !title.isEmpty()) {
        metadata = artist + " - " + title;
    } else if (!title.isEmpty()) {
        metadata = title;
    } else if (!artist.isEmpty()) {
        metadata = artist;
    }
    
    if (!metadata.isEmpty()) {
        qDebug() << "Metadata:" << metadata;
        emit metadataChanged(metadata);
    }
}

void AudioStreamer::attemptReconnect() {
    reconnectAttempts++;
    qDebug() << "Reconnect attempt" << reconnectAttempts << "of" << MAX_RECONNECT_ATTEMPTS;
    
    emit reconnecting();
    
    if (!currentUrl.isEmpty()) {
        player->stop();
        player->setSource(QUrl(currentUrl));
        player->play();
    }
    
    if (reconnectAttempts >= MAX_RECONNECT_ATTEMPTS) {
        emit errorOccurred("Failed to reconnect after " + 
                          QString::number(MAX_RECONNECT_ATTEMPTS) + " attempts");
        currentUrl.clear();
    }
}
