#include "radioplayer.h"
#include <QApplication>
#include <QIcon>
#include <QMessageBox>
#include <QDebug>
#include <QFileInfo>
#include <QDir>

RadioPlayer::RadioPlayer(QObject* parent)
    : QObject(parent)
    , trayIcon(nullptr)
    , trayMenu(nullptr)
    , currentStationIndex(-1)
    , isPlaying(false)
{
    audioStreamer = new AudioStreamer(this);
    stationManager = new StationManager();
    configManager = new ConfigManager();
    
    // Connect audio streamer signals
    connect(audioStreamer, &AudioStreamer::playbackStarted,
            this, &RadioPlayer::onPlaybackStarted);
    connect(audioStreamer, &AudioStreamer::playbackStopped,
            this, &RadioPlayer::onPlaybackStopped);
    connect(audioStreamer, &AudioStreamer::errorOccurred,
            this, &RadioPlayer::onErrorOccurred);
    connect(audioStreamer, &AudioStreamer::metadataChanged,
            this, &RadioPlayer::onMetadataChanged);
    connect(audioStreamer, &AudioStreamer::reconnecting,
            this, &RadioPlayer::onReconnecting);
}

RadioPlayer::~RadioPlayer() {
    saveState();
    delete stationManager;
    delete configManager;
}

bool RadioPlayer::initialize() {
    // Check system tray availability
    if (!QSystemTrayIcon::isSystemTrayAvailable()) {
        qCritical() << "System tray is not available!";
        return false;
    }
    
    // Load stations
    QStringList possiblePaths = {
        QDir::currentPath() + "/assets/stations.json",
        QCoreApplication::applicationDirPath() + "/assets/stations.json",
        QCoreApplication::applicationDirPath() + "/../share/radioplayer/stations.json",
        "/usr/share/radioplayer/stations.json",
        "/usr/local/share/radioplayer/stations.json"
    };
    
    bool stationsLoaded = false;
    for (const QString& path : possiblePaths) {
        qDebug() << "Trying to load stations from:" << path;
        if (QFileInfo::exists(path)) {
            if (stationManager->loadStations(path)) {
                qDebug() << "Stations loaded from:" << path;
                stationsLoaded = true;
                break;
            }
        }
    }
    
    if (!stationsLoaded || stationManager->getStationCount() == 0) {
        qCritical() << "Failed to load radio stations!";
        return false;
    }
    
    // Restore settings
    int savedVolume = configManager->getVolume();
    audioStreamer->setVolume(savedVolume);
    
    currentStationIndex = configManager->getLastStation();
    if (currentStationIndex >= stationManager->getStationCount()) {
        currentStationIndex = 0;
    }
    
    // Create tray icon and menu
    createTrayIcon();
    createMenu();
    
    trayIcon->show();
    
    // Auto-play if was playing on last exit
    if (configManager->getWasPlaying()) {
        playStation(currentStationIndex);
    }
    
    return true;
}

void RadioPlayer::createTrayIcon() {
    trayIcon = new QSystemTrayIcon(this);
    
    // Try to load icon from multiple locations
    QStringList iconPaths = {
        QDir::currentPath() + "/assets/icon.png",
        QCoreApplication::applicationDirPath() + "/assets/icon.png",
        QCoreApplication::applicationDirPath() + "/../share/radioplayer/icon.png",
        "/usr/share/radioplayer/icon.png",
        "/usr/local/share/radioplayer/icon.png"
    };
    
    QIcon icon;
    for (const QString& path : iconPaths) {
        if (QFileInfo::exists(path)) {
            icon = QIcon(path);
            qDebug() << "Icon loaded from:" << path;
            break;
        }
    }
    
    // Fallback to default icon if custom icon not found
    if (icon.isNull()) {
        qWarning() << "Custom icon not found, using default";
        icon = QIcon::fromTheme("audio-radio", QIcon::fromTheme("multimedia-player"));
    }
    
    trayIcon->setIcon(icon);
    trayIcon->setToolTip("Radio Player - Stopped");
    
    connect(trayIcon, &QSystemTrayIcon::activated,
            this, &RadioPlayer::onTrayIconActivated);
}

void RadioPlayer::createMenu() {
    trayMenu = new QMenu();
    
    // Play action
    playAction = new QAction("▶ Play", this);
    connect(playAction, &QAction::triggered, this, &RadioPlayer::onPlayClicked);
    trayMenu->addAction(playAction);
    
    // Stop action
    stopAction = new QAction("⏹ Stop", this);
    stopAction->setEnabled(false);
    connect(stopAction, &QAction::triggered, this, &RadioPlayer::onStopClicked);
    trayMenu->addAction(stopAction);
    
    trayMenu->addSeparator();
    
    // Stations submenu
    stationsMenu = new QMenu("📻 Stations", trayMenu);
    QVector<Station> stations = stationManager->getAllStations();
    
    for (int i = 0; i < stations.size(); ++i) {
        QAction* stationAction = new QAction(stations[i].name, this);
        stationAction->setData(i);
        stationAction->setCheckable(true);
        if (i == currentStationIndex) {
            stationAction->setChecked(true);
        }
        connect(stationAction, &QAction::triggered, this, &RadioPlayer::onStationSelected);
        stationsMenu->addAction(stationAction);
    }
    
    trayMenu->addMenu(stationsMenu);
    
    // Volume submenu
    volumeMenu = new QMenu("🔊 Volume", trayMenu);
    
    // Create volume level actions
    QList<int> volumeLevels = {0, 25, 50, 75, 100};
    int currentVolume = configManager->getVolume();
    
    for (int level : volumeLevels) {
        QAction* volumeAction = new QAction(QString("%1%").arg(level), this);
        volumeAction->setData(level);
        volumeAction->setCheckable(true);
        
        // Check the closest volume level
        if (qAbs(level - currentVolume) < 13) {
            volumeAction->setChecked(true);
        }
        
        connect(volumeAction, &QAction::triggered, [this, level]() {
            // Update all actions in the volume menu
            foreach (QAction* a, this->volumeMenu->actions()) {
                a->setChecked(false);
            }
            // Check the selected one
            QAction* sender = qobject_cast<QAction*>(this->sender());
            if (sender) {
                sender->setChecked(true);
            }
            onVolumeChanged(level);
        });
        
        volumeMenu->addAction(volumeAction);
    }
    
    trayMenu->addMenu(volumeMenu);
    
    trayMenu->addSeparator();
    
    // Discover stations action
    QAction* discoverAction = new QAction("📡 Discover Stations", this);
    connect(discoverAction, &QAction::triggered, this, &RadioPlayer::onDiscoverStationsClicked);
    trayMenu->addAction(discoverAction);
    
    // About action
    aboutAction = new QAction("ℹ About", this);
    connect(aboutAction, &QAction::triggered, this, &RadioPlayer::onAboutClicked);
    trayMenu->addAction(aboutAction);
    
    // Quit action
    quitAction = new QAction("✕ Quit", this);
    connect(quitAction, &QAction::triggered, this, &RadioPlayer::onQuitClicked);
    trayMenu->addAction(quitAction);
    
    trayIcon->setContextMenu(trayMenu);
}

void RadioPlayer::onTrayIconActivated(QSystemTrayIcon::ActivationReason reason) {
    if (reason == QSystemTrayIcon::Trigger || reason == QSystemTrayIcon::DoubleClick) {
        // Toggle play/stop
        if (isPlaying) {
            onStopClicked();
        } else {
            onPlayClicked();
        }
    }
}

void RadioPlayer::onPlayClicked() {
    playStation(currentStationIndex);
}

void RadioPlayer::onStopClicked() {
    audioStreamer->stop();
}

void RadioPlayer::onStationSelected() {
    QAction* action = qobject_cast<QAction*>(sender());
    if (action) {
        int stationIndex = action->data().toInt();
        
        // Update checked state
        foreach (QAction* a, stationsMenu->actions()) {
            a->setChecked(a == action);
        }
        
        playStation(stationIndex);
    }
}

void RadioPlayer::onVolumeChanged(int value) {
    audioStreamer->setVolume(value);
    configManager->setVolume(value);
}

void RadioPlayer::onQuitClicked() {
    saveState();
    QApplication::quit();
}

void RadioPlayer::onAboutClicked() {
    QMessageBox aboutBox;
    aboutBox.setWindowTitle("About Radio Player");
    aboutBox.setIcon(QMessageBox::Information);
    aboutBox.setTextFormat(Qt::RichText);
    
    QString aboutText = QString(
        "<h2>Radio Player v1.0</h2>"
        "<p>A lightweight system-tray online radio player</p>"
        "<p><b>Built with:</b> Qt 6 Framework</p>"
        "<p><b>Audio Backend:</b> Qt Multimedia + GStreamer</p>"
        "<p><b>Station Database:</b> Radio Browser API (30,000+ stations)</p>"
        "<br>"
        "<p><b>Features:</b></p>"
        "<ul>"
        "<li>System tray integration</li>"
        "<li>API station discovery (search by country/genre/name)</li>"
        "<li>pre-configured stations</li>"
        "<li>Auto-reconnect on network failures</li>"
        "<li>Persistent settings</li>"
        "<li>Desktop notifications</li>"
        "<li>Metadata display</li>"
        "</ul>"
        "<br>"
        "<p><b>Source Code:</b></p>"
        "<p>📦 <a href='https://github.com/HossamSaberr/RadioPlayer'>View on GitHub</a></p>"
        "<br>"
        "<p><b>Contact:</b></p>"
        "<p>🌐 Portfolio: <a href='https://hossam-portfolio-one.vercel.app/'>HossamSaberr</a></p>"
        "<p>✉ Email: <a href='mailto:hosssam.sabeer@gmail.com'>hosssam.sabeer@gmail.com</a></p>"
        "<br>"
        "<p><i>Enjoy your radio!</i></p>"
    ).arg(stationManager->getStationCount());
    
    aboutBox.setText(aboutText);
    aboutBox.setTextInteractionFlags(Qt::TextBrowserInteraction);
    aboutBox.exec();
}

void RadioPlayer::onPlaybackStarted(const QString& stationName) {
    isPlaying = true;
    updatePlaybackState();
    
    QString message = currentStationName.isEmpty() ? "Playback started" : currentStationName;
    showNotification("▶ Now Playing", message);
}

void RadioPlayer::onPlaybackStopped() {
    isPlaying = false;
    updatePlaybackState();
    showNotification("⏹ Stopped", "Playback stopped");
}

void RadioPlayer::onErrorOccurred(const QString& error) {
    qWarning() << "Error:" << error;
    showNotification("⚠ Error", error);
    isPlaying = false;
    updatePlaybackState();
}

void RadioPlayer::onMetadataChanged(const QString& metadata) {
    qDebug() << "Now playing:" << metadata;
    
    QString tooltipText = "Radio Player - " + currentStationName;
    if (!metadata.isEmpty()) {
        tooltipText += "\n" + metadata;
    }
    trayIcon->setToolTip(tooltipText);
}

void RadioPlayer::onReconnecting() {
    showNotification("🔄 Reconnecting", "Attempting to reconnect to stream...");
}

void RadioPlayer::updatePlaybackState() {
    playAction->setEnabled(!isPlaying);
    stopAction->setEnabled(isPlaying);
    
    if (isPlaying) {
        trayIcon->setToolTip("Radio Player - Playing: " + currentStationName);
    } else {
        trayIcon->setToolTip("Radio Player - Stopped");
    }
}

void RadioPlayer::showNotification(const QString& title, const QString& message) {
    if (trayIcon) {
        trayIcon->showMessage(title, message, QSystemTrayIcon::Information, 3000);
    }
}

void RadioPlayer::playStation(int stationIndex) {
    if (stationIndex < 0 || stationIndex >= stationManager->getStationCount()) {
        qWarning() << "Invalid station index:" << stationIndex;
        return;
    }
    
    Station station = stationManager->getStation(stationIndex);
    currentStationIndex = stationIndex;
    currentStationName = station.name;
    
    configManager->setLastStation(stationIndex);
    
    qDebug() << "Playing station:" << station.name << "URL:" << station.url;
    audioStreamer->play(station.url);
}

void RadioPlayer::saveState() {
    configManager->setWasPlaying(isPlaying);
    configManager->setLastStation(currentStationIndex);
}

void RadioPlayer::onDiscoverStationsClicked() {
    StationBrowser* browser = new StationBrowser();
    connect(browser, &StationBrowser::stationSelected,
            this, &RadioPlayer::onApiStationSelected);
    browser->exec();
    browser->deleteLater();
}

void RadioPlayer::onApiStationSelected(const Station& station) {
    // Play the station directly from API
    currentStationName = station.name;
    currentStationIndex = -1; // Mark as API station (not from local list)
    
    qDebug() << "Playing API station:" << station.name << "URL:" << station.url;
    audioStreamer->play(station.url);
}
