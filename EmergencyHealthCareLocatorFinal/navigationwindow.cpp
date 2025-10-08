#include "navigationwindow.h"

NavigationWindow::NavigationWindow(QString hospital, double dist,
                                   double uLat, double uLon,
                                   double hLat, double hLon,
                                   QWidget *parent)
    : QWidget(parent), hospitalName(hospital), distance(dist),
      userLat(uLat), userLon(uLon), hospLat(hLat), hospLon(hLon)
{
    layout = new QVBoxLayout(this);

    // Step 1: Finding route
    messageLabel = new QLabel("Finding route...");
    continueBtn = new QPushButton("Continue");

    layout->addWidget(messageLabel);
    layout->addWidget(continueBtn);

    connect(continueBtn, &QPushButton::clicked, this, &NavigationWindow::onContinueClicked);
}

void NavigationWindow::onContinueClicked()
{
    // Remove step 1 widgets
    layout->removeWidget(messageLabel);
    layout->removeWidget(continueBtn);
    messageLabel->deleteLater();
    continueBtn->deleteLater();

    // Step 2: Show navigation info
    routeLabel = new QLabel(
        QString("Click the button below to get directions from your location to %1\nDistance: %2 km")
        .arg(hospitalName).arg(distance, 0, 'f', 2)
    );
    openMapsBtn = new QPushButton("Open Maps");

    layout->addWidget(routeLabel);
    layout->addWidget(openMapsBtn);

    connect(openMapsBtn, &QPushButton::clicked, this, &NavigationWindow::onOpenMapsClicked);
}

void NavigationWindow::onOpenMapsClicked()
{
    QString url = QString("https://www.google.com/maps/dir/%1,%2/%3,%4")
                  .arg(userLat).arg(userLon)
                  .arg(hospLat).arg(hospLon);
    QDesktopServices::openUrl(QUrl(url));
}
