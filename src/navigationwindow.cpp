#include "navigationwindow.h"
#include <QPixmap>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QDesktopServices>
#include <QUrl>
#include <QGuiApplication>
#include <QScreen>
#include <QDebug>

NavigationWindow::NavigationWindow(QString hospital, double dist,
                                   double uLat, double uLon,
                                   double hLat, double hLon,
                                   QWidget *parent)
    : QWidget(parent), hospitalName(hospital), distance(dist),
      userLat(uLat), userLon(uLon), hospLat(hLat), hospLon(hLon)
{
    // --- Window setup ---
    this->setFixedSize(700, 400);
    this->move(QGuiApplication::primaryScreen()->geometry().center() - this->rect().center());

    layout = new QVBoxLayout(this);

    // --- Map Preview ---
    QLabel *mapPreview = new QLabel();
    mapPreview->setAlignment(Qt::AlignCenter);
    QLabel *heading = new QLabel("<h3>Click on the below button to get Directions</h3>");
    heading->setAlignment(Qt::AlignHCenter);
    layout->addWidget(heading);

    QString mapPath = QCoreApplication::applicationDirPath() + "/../Resources/map.png";
    QPixmap pixmap(mapPath);

    if (pixmap.isNull()) {
        mapPreview->setText("Map preview not available!");
        qWarning() << "Cannot load map.png! Check path:" << mapPath;
    } else {
        int maxWidth = 700;   // leave some space for layout
        int maxHeight = 300;  // leave space for route info + button

        // Scale proportionally to fit window nicely
        pixmap = pixmap.scaled(maxWidth, maxHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        mapPreview->setPixmap(pixmap);
    }

    layout->addWidget(mapPreview);

    // --- Route Info ---
    routeLabel = new QLabel(
        QString("<b>Your Location ---> %1</b><br>Distance: %2 km")
        .arg(hospitalName)
        .arg(distance, 0, 'f', 2)
    );
    routeLabel->setAlignment(Qt::AlignHCenter);
    layout->addWidget(routeLabel);

    // --- Open Maps Button ---
    openMapsBtn = new QPushButton("Open Maps");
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


