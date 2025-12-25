#ifndef RADIOPLAYER_H
#define RADIOPLAYER_H

#include <QObject>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>
#include "audiostreamer.h"
#include "stationmanager.h"
#include "configmanager.h"
#include "stationbrowser.h"

class RadioPlayer : public QObject {
    Q_OBJECT

public:
    explicit RadioPlayer(QObject* parent = nullptr);
    ~RadioPlayer();

    bool initialize();

private slots:
    void onTrayIconActivated(QSystemTrayIcon::ActivationReason reason);
    void onPlayClicked();
    void onStopClicked();
    void onStationSelected();
    void onVolumeChanged(int value);
    void onQuitClicked();
    void onAboutClicked();
    void onDiscoverStationsClicked();
    void onApiStationSelected(const Station& station);
    
    void onPlaybackStarted(const QString& stationName);
    void onPlaybackStopped();
    void onErrorOccurred(const QString& error);
    void onMetadataChanged(const QString& metadata);
    void onReconnecting();

private:
    void createTrayIcon();
    void createMenu();
    void updatePlaybackState();
    void showNotification(const QString& title, const QString& message);
    void playStation(int stationIndex);
    void saveState();
    
    QSystemTrayIcon* trayIcon;
    QMenu* trayMenu;
    QMenu* stationsMenu;
    QMenu* volumeMenu;
    
    QAction* playAction;
    QAction* stopAction;
    QAction* aboutAction;
    QAction* quitAction;
    
    AudioStreamer* audioStreamer;
    StationManager* stationManager;
    ConfigManager* configManager;
    
    int currentStationIndex;
    QString currentStationName;
    bool isPlaying;
};

#endif 
