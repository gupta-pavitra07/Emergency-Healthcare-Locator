#ifndef DOCTORLISTWINDOW_H
#define DOCTORLISTWINDOW_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include "navigationwindow.h"
#include "doctordetailswindow.h"
#include "hospitaldetailswindow.h"
#include "mainwindow.h"

class DoctorListWindow : public QWidget {
    Q_OBJECT
public:
    explicit DoctorListWindow(const QVector<Doctor> &doctors,
                              const QVector<Hospital> &hospitals,
                              const EmergencyCase &currentCase,
                              QWidget *parent = nullptr);

private slots:
    void onViewDoctor();
    void onViewHospital();
    void onFindRoute();

private:
    QVector<Doctor> doctors;
    QVector<Hospital> hospitals;
    EmergencyCase currentCase;

    QTableWidget *table;
    QPushButton *btnDoctorDetails;
    QPushButton *btnHospitalDetails;
    QPushButton *btnFindRoute;
    QVector<QPair<Doctor, double>> displayed;

    int getSelectedRow();
};

#endif
