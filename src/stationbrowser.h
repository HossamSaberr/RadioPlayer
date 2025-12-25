#ifndef STATIONBROWSER_H
#define STATIONBROWSER_H

#include <QDialog>
#include <QListWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include "apiclient.h"
#include "stationmanager.h"

class StationBrowser : public QDialog {
    Q_OBJECT

public:
    explicit StationBrowser(QWidget* parent = nullptr);
    ~StationBrowser();

signals:
    void stationSelected(const Station& station);

private slots:
    void onSearchClicked();
    void onStationsReceived(const QVector<Station>& stations);
    void onErrorOccurred(const QString& error);
    void onStationDoubleClicked(QListWidgetItem* item);
    void onAddToFavoritesClicked();

private:
    void setupUI();
    void populateCountries();
    void populateGenres();
    
    ApiClient* apiClient;
    
    QComboBox* searchTypeCombo;
    QComboBox* countryCombo;
    QComboBox* genreCombo;
    QLineEdit* searchInput;
    QPushButton* searchButton;
    QListWidget* resultsList;
    QPushButton* addButton;
    QLabel* statusLabel;
    
    QLabel* countryLabel;
    QLabel* genreLabel;
    QLabel* nameLabel;
    
    QVector<Station> currentStations;
};

#endif 
