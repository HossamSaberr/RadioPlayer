#include <QApplication>
#include <QMessageBox>
#include <QDebug>
#include "radioplayer.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    QApplication::setApplicationName("RadioPlayer");
    QApplication::setApplicationVersion("1.0.0");
    QApplication::setOrganizationName("RadioPlayer");
    
    QApplication::setQuitOnLastWindowClosed(false);
    
    // Check if system tray is available
    if (!QSystemTrayIcon::isSystemTrayAvailable()) {
        QMessageBox::critical(nullptr, "System Tray",
                            "System tray is not available on this system.\n"
                            "Please ensure your desktop environment supports system tray icons.");
        return 1;
    }
    
    // Create and initialize radio player
    RadioPlayer player;
    if (!player.initialize()) {
        QMessageBox::critical(nullptr, "Initialization Error",
                            "Failed to initialize Radio Player.\n"
                            "Please check that stations.json exists and is valid.");
        return 1;
    }
    
    qDebug() << "Radio Player started successfully";
    
    return app.exec();
}
