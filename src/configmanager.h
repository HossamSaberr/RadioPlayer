#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <QSettings>
#include <QString>

class ConfigManager {
public:
    ConfigManager();
    ~ConfigManager();

    // Volume settings
    int getVolume() const;
    void setVolume(int volume);

    // Last played station
    int getLastStation() const;
    void setLastStation(int stationIndex);

    // Auto-start preference
    bool getAutoStart() const;
    void setAutoStart(bool enabled);

    // Was playing on last exit
    bool getWasPlaying() const;
    void setWasPlaying(bool playing);

private:
    QSettings* settings;
};

#endif 
