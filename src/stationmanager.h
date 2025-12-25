#ifndef STATIONMANAGER_H
#define STATIONMANAGER_H

#include <QString>
#include <QVector>

struct Station {
    QString name;
    QString url;
};

class StationManager {
public:
    StationManager();
    
    bool loadStations(const QString& filePath);
    int getStationCount() const;
    Station getStation(int index) const;
    QVector<Station> getAllStations() const;
    
private:
    QVector<Station> stations;
};

#endif 
