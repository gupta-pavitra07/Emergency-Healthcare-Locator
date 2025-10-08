#ifndef NAVIGATIONWINDOW_H
#define NAVIGATIONWINDOW_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QDesktopServices>
#include <QUrl>

class NavigationWindow : public QWidget
{
    Q_OBJECT
public:
    NavigationWindow(QString hospitalName, double distance,
                     double userLat, double userLon,
                     double hospLat, double hospLon,
                     QWidget *parent = nullptr);

private slots:
    void onContinueClicked();
    void onOpenMapsClicked();

private:
    QString hospitalName;
    double distance;
    double userLat, userLon;
    double hospLat, hospLon;

    QLabel *messageLabel;
    QPushButton *continueBtn;
    QLabel *routeLabel;
    QPushButton *openMapsBtn;

    QVBoxLayout *layout;
};

#endif 
