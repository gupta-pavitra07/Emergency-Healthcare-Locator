#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "navigationwindow.h"

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QFile>
#include <QTextStream>
#include <QtMath>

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

private slots:
    void registerEmergency();
    void onDoctorSelected(int row, int column);

private:
    // Data
    QVector<EmergencyCase> emergencyCases;
    QVector<Doctor> doctors;
    QVector<Hospital> hospitals;
    EmergencyCase registeredCase;   
    int lastSelectedDoctorIndex = -1;  

    // Registration UI
    QLineEdit *nameEdit;
    QLineEdit *ageEdit;
    QLineEdit *contactEdit;
    QLineEdit *emergencyTypeEdit;
    QLineEdit *latEdit;
    QLineEdit *lonEdit;
    QPushButton *registerBtn;

    // Doctor display UI
    QTableWidget *doctorTable;

    // Helpers
    bool loadDoctors(const QString &path);
    double haversine(double lat1, double lon1, double lat2, double lon2);
    void showDoctors(const QString &emergencyType, double userLat, double userLon);
    bool loadHospitals(const QString &path);
    void showHospitalInfo(const QString &hospitalName);

};

#endif 
