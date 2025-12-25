#include "configmanager.h"
#include <QCoreApplication>

ConfigManager::ConfigManager() {
    QCoreApplication::setOrganizationName("RadioPlayer");
    QCoreApplication::setApplicationName("RadioPlayer");
    settings = new QSettings(QSettings::NativeFormat, QSettings::UserScope,
                            "RadioPlayer", "RadioPlayer");
}

ConfigManager::~ConfigManager() {
    delete settings;
}

int ConfigManager::getVolume() const {
    return settings->value("audio/volume", 50).toInt();
}

void ConfigManager::setVolume(int volume) {
    settings->setValue("audio/volume", volume);
    settings->sync();
}

int ConfigManager::getLastStation() const {
    return settings->value("playback/lastStation", 0).toInt();
}

void ConfigManager::setLastStation(int stationIndex) {
    settings->setValue("playback/lastStation", stationIndex);
    settings->sync();
}

bool ConfigManager::getAutoStart() const {
    return settings->value("general/autoStart", false).toBool();
}

void ConfigManager::setAutoStart(bool enabled) {
    settings->setValue("general/autoStart", enabled);
    settings->sync();
}

bool ConfigManager::getWasPlaying() const {
    return settings->value("playback/wasPlaying", false).toBool();
}

void ConfigManager::setWasPlaying(bool playing) {
    settings->setValue("playback/wasPlaying", playing);
    settings->sync();
}
