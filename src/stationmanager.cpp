#include "stationmanager.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDebug>

StationManager::StationManager() {
}

bool StationManager::loadStations(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Could not open stations file:" << filePath;
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {
        qWarning() << "Stations file is not a JSON array";
        return false;
    }

    QJsonArray stationsArray = doc.array();
    stations.clear();

    for (const QJsonValue& value : stationsArray) {
        if (value.isObject()) {
            QJsonObject obj = value.toObject();
            Station station;
            station.name = obj["name"].toString();
            station.url = obj["url"].toString();
            
            if (!station.name.isEmpty() && !station.url.isEmpty()) {
                stations.append(station);
            }
        }
    }

    qDebug() << "Loaded" << stations.size() << "stations";
    return !stations.isEmpty();
}

int StationManager::getStationCount() const {
    return stations.size();
}

Station StationManager::getStation(int index) const {
    if (index >= 0 && index < stations.size()) {
        return stations[index];
    }
    return Station{"", ""};
}

QVector<Station> StationManager::getAllStations() const {
    return stations;
}
