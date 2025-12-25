#include "stationbrowser.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QDebug>

StationBrowser::StationBrowser(QWidget* parent)
    : QDialog(parent)
{
    apiClient = new ApiClient(this);
    
    connect(apiClient, &ApiClient::stationsReceived,
            this, &StationBrowser::onStationsReceived);
    connect(apiClient, &ApiClient::errorOccurred,
            this, &StationBrowser::onErrorOccurred);
    
    setupUI();
    setWindowTitle("Discover Radio Stations");
    resize(600, 500);
}

StationBrowser::~StationBrowser() {
}

void StationBrowser::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Search controls
    QGroupBox* searchGroup = new QGroupBox("Search Options");
    QVBoxLayout* searchLayout = new QVBoxLayout();
    
    // Search type selector
    QHBoxLayout* typeLayout = new QHBoxLayout();
    typeLayout->addWidget(new QLabel("Search by:"));
    searchTypeCombo = new QComboBox();
    searchTypeCombo->addItem("Country");
    searchTypeCombo->addItem("Genre");
    searchTypeCombo->addItem("Name");
    searchTypeCombo->addItem("Top Stations");
    typeLayout->addWidget(searchTypeCombo);
    typeLayout->addStretch();
    searchLayout->addLayout(typeLayout);
    
    // Country selector
    QHBoxLayout* countryLayout = new QHBoxLayout();
    countryLabel = new QLabel("Country:");
    countryLayout->addWidget(countryLabel);
    countryCombo = new QComboBox();
    populateCountries();
    countryLayout->addWidget(countryCombo);
    searchLayout->addLayout(countryLayout);
    
    // Genre selector
    QHBoxLayout* genreLayout = new QHBoxLayout();
    genreLabel = new QLabel("Genre:");
    genreCombo = new QComboBox();
    populateGenres();
    genreLayout->addWidget(genreLabel);
    genreLayout->addWidget(genreCombo);
    searchLayout->addLayout(genreLayout);
    genreCombo->hide();
    genreLabel->hide();
    
    // Name search input
    QHBoxLayout* nameLayout = new QHBoxLayout();
    nameLabel = new QLabel("Name:");
    searchInput = new QLineEdit();
    searchInput->setPlaceholderText("Enter station name...");
    nameLayout->addWidget(nameLabel);
    nameLayout->addWidget(searchInput);
    searchLayout->addLayout(nameLayout);
    searchInput->hide();
    nameLabel->hide();
    
    // Search button
    searchButton = new QPushButton("🔍 Search");
    searchLayout->addWidget(searchButton);
    
    searchGroup->setLayout(searchLayout);
    mainLayout->addWidget(searchGroup);
    
    // Results list
    QLabel* resultsLabel = new QLabel("Results:");
    mainLayout->addWidget(resultsLabel);
    
    resultsList = new QListWidget();
    connect(resultsList, &QListWidget::itemDoubleClicked,
            this, &StationBrowser::onStationDoubleClicked);
    mainLayout->addWidget(resultsList);
    
    // Status label
    statusLabel = new QLabel("Select search criteria and click Search");
    statusLabel->setStyleSheet("color: gray; font-style: italic;");
    mainLayout->addWidget(statusLabel);
    
    // Bottom buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    addButton = new QPushButton("▶ Play Station");
    addButton->setEnabled(false);
    QPushButton* closeButton = new QPushButton("Close");
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(closeButton);
    mainLayout->addLayout(buttonLayout);
    
    // Connect signals
    connect(searchTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            [this](int index) {
                countryCombo->setVisible(index == 0);
                countryLabel->setVisible(index == 0);
                
                genreCombo->setVisible(index == 1);
                genreLabel->setVisible(index == 1);
                
                searchInput->setVisible(index == 2);
                nameLabel->setVisible(index == 2);
            });
    
    connect(searchButton, &QPushButton::clicked, this, &StationBrowser::onSearchClicked);
    connect(addButton, &QPushButton::clicked, this, &StationBrowser::onAddToFavoritesClicked);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::reject);
    
    connect(resultsList, &QListWidget::itemSelectionChanged, [this]() {
        addButton->setEnabled(resultsList->currentRow() >= 0);
    });
}

void StationBrowser::populateCountries() {
    QStringList countries = {
        "Egypt", "United States", "United Kingdom", "Canada", "Australia",
        "Germany", "France", "Italy", "Spain", "Brazil", "Japan", 
        "India", "Saudi Arabia", "UAE", "Lebanon", "Jordan"
    };
    countryCombo->addItems(countries);
}

void StationBrowser::populateGenres() {
    QStringList genres = {
        "pop", "rock", "jazz", "classical", "electronic", "hip hop",
        "country", "blues", "reggae", "folk", "metal", "dance",
        "rnb", "soul", "indie", "alternative", "ambient", "news", "talk", "sports"
    };
    genreCombo->addItems(genres);
}

void StationBrowser::onSearchClicked() {
    int searchType = searchTypeCombo->currentIndex();
    
    resultsList->clear();
    currentStations.clear();
    statusLabel->setText("Searching...");
    addButton->setEnabled(false);
    
    switch (searchType) {
        case 0: // Country
            apiClient->searchStationsByCountry(countryCombo->currentText());
            break;
        case 1: // Genre
            apiClient->searchStationsByGenre(genreCombo->currentText());
            break;
        case 2: // Name
            if (searchInput->text().isEmpty()) {
                statusLabel->setText("Please enter a station name");
                return;
            }
            apiClient->searchStationsByName(searchInput->text());
            break;
        case 3: // Top stations
            apiClient->getTopStations(50);
            break;
    }
}

void StationBrowser::onStationsReceived(const QVector<Station>& stations) {
    currentStations = stations;
    resultsList->clear();
    
    if (stations.isEmpty()) {
        statusLabel->setText("No stations found");
        return;
    }
    
    for (const Station& station : stations) {
        resultsList->addItem(station.name);
    }
    
    statusLabel->setText(QString("Found %1 stations").arg(stations.size()));
}

void StationBrowser::onErrorOccurred(const QString& error) {
    statusLabel->setText("Error: " + error);
    QMessageBox::warning(this, "Error", "Failed to fetch stations:\n" + error);
}

void StationBrowser::onStationDoubleClicked(QListWidgetItem* item) {
    onAddToFavoritesClicked();
}

void StationBrowser::onAddToFavoritesClicked() {
    int row = resultsList->currentRow();
    if (row < 0 || row >= currentStations.size()) {
        return;
    }
    
    Station selectedStation = currentStations[row];
    emit stationSelected(selectedStation);
    
    QMessageBox::information(this, "Station Selected",
                            QString("Now playing:\n%1").arg(selectedStation.name));
}
