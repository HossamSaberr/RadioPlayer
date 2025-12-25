#include "apiclient.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QUrlQuery>
#include <QDebug>

ApiClient::ApiClient(QObject* parent)
    : QObject(parent)
    , apiBaseUrl("https://de1.api.radio-browser.info")
{
    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished,
            this, &ApiClient::onReplyFinished);
}

ApiClient::~ApiClient() {
}

void ApiClient::searchStationsByCountry(const QString& country) {
    QUrl url(apiBaseUrl + "/json/stations/bycountry/" + country);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "RadioPlayer/1.0");
    
    qDebug() << "Searching stations by country:" << country;
    networkManager->get(request);
}

void ApiClient::searchStationsByGenre(const QString& genre) {
    QUrl url(apiBaseUrl + "/json/stations/bytag/" + genre);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "RadioPlayer/1.0");
    
    qDebug() << "Searching stations by genre:" << genre;
    networkManager->get(request);
}

void ApiClient::searchStationsByName(const QString& name) {
    QUrl url(apiBaseUrl + "/json/stations/search");
    QUrlQuery query;
    query.addQueryItem("name", name);
    query.addQueryItem("limit", "50");
    url.setQuery(query);
    
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "RadioPlayer/1.0");
    
    qDebug() << "Searching stations by name:" << name;
    networkManager->get(request);
}

void ApiClient::getTopStations(int limit) {
    QUrl url(apiBaseUrl + "/json/stations/topvote/" + QString::number(limit));
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "RadioPlayer/1.0");
    
    qDebug() << "Getting top" << limit << "stations";
    networkManager->get(request);
}

void ApiClient::onReplyFinished(QNetworkReply* reply) {
    if (reply->error() != QNetworkReply::NoError) {
        qWarning() << "Network error:" << reply->errorString();
        emit errorOccurred("Network error: " + reply->errorString());
        reply->deleteLater();
        return;
    }
    
    QByteArray data = reply->readAll();
    QVector<Station> stations = parseStationsJson(data);
    
    qDebug() << "Received" << stations.size() << "stations from API";
    emit stationsReceived(stations);
    
    reply->deleteLater();
}

QVector<Station> ApiClient::parseStationsJson(const QByteArray& data) {
    QVector<Station> stations;
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {
        qWarning() << "API response is not a JSON array";
        return stations;
    }
    
    QJsonArray stationsArray = doc.array();
    for (const QJsonValue& value : stationsArray) {
        if (value.isObject()) {
            QJsonObject obj = value.toObject();
            
            Station station;
            station.name = obj["name"].toString();
            station.url = obj["url_resolved"].toString();
            
            if (station.url.isEmpty()) {
                station.url = obj["url"].toString();
            }
            
            // Only add stations with valid name and URL
            if (!station.name.isEmpty() && !station.url.isEmpty()) {
                stations.append(station);
            }
        }
    }
    
    return stations;
}
