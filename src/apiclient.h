#ifndef APICLIENT_H
#define APICLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QVector>
#include "stationmanager.h"

class ApiClient : public QObject {
    Q_OBJECT

public:
    explicit ApiClient(QObject* parent = nullptr);
    ~ApiClient();

    void searchStationsByCountry(const QString& country);
    void searchStationsByGenre(const QString& genre);
    void searchStationsByName(const QString& name);
    void getTopStations(int limit = 20);

signals:
    void stationsReceived(const QVector<Station>& stations);
    void errorOccurred(const QString& error);

private slots:
    void onReplyFinished(QNetworkReply* reply);

private:
    QNetworkAccessManager* networkManager;
    QString apiBaseUrl;
    
    QVector<Station> parseStationsJson(const QByteArray& data);
};

#endif 
