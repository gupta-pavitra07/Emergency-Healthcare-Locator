#ifndef DOCTORDETAILSWINDOW_H
#define DOCTORDETAILSWINDOW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include "mainwindow.h"

class DoctorDetailsWindow : public QWidget {
    Q_OBJECT
public:
    explicit DoctorDetailsWindow(const Doctor &d, QWidget *parent = nullptr);

private slots:
    void goBack();

private:
    Doctor doctor;
};

#endif
