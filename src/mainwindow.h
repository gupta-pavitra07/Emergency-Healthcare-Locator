#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "navigationwindow.h"
#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QFile>
#include <QTextStream>
#include <QtMath>
#include <QComboBox>

#include <QGeoPositionInfoSource>
#include <QGeoCoordinate>

struct EmergencyCase {
    QString name;
    int age;
    QString contact;
    QString emergencyType;
    double latitude;
    double longitude;
};

struct Doctor {
    QString name;
    QString specialty;
    QString hospital;
    QString contact;
    double latitude;
    double longitude;
    QString experience;   // NEW
    QString fees;         // NEW
};


struct Hospital {
    QString name;
    int beds;
    int icu;
    int ventilators;
    QString ambulance;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    static double haversine(double lat1, double lon1, double lat2, double lon2);

private slots:
    void registerEmergency();

    // GPS handlers
    void fetchUserLocation();
    void onGpsPositionUpdated(const QGeoPositionInfo &info);
    void onPositionError(QGeoPositionInfoSource::Error error);

private:
    QVector<EmergencyCase> emergencyCases;
    QVector<Doctor> doctors;
    QVector<Hospital> hospitals;
    EmergencyCase registeredCase;

    // --- UI ---
    QLineEdit *nameEdit;
    QLineEdit *ageEdit;
    QLineEdit *contactEdit;
    QLineEdit *emergencyTypeEdit;
    QComboBox *emergencyBox;
    QPushButton *registerBtn;

    QPushButton *autoLocationBtn;
    QLabel *locationLabel;


    // GPS
    QGeoPositionInfoSource *geoSource = nullptr;
    bool haveLocation = false;
    bool hasRegisteredCase = false;

    // Helpers
    bool loadDoctors(const QString &path);
    bool loadHospitals(const QString &path);

};

#endif

