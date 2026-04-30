#ifndef HOSPITALDETAILSWINDOW_H
#define HOSPITALDETAILSWINDOW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include "mainwindow.h"

class HospitalDetailsWindow : public QWidget {
    Q_OBJECT
public:
    explicit HospitalDetailsWindow(const Hospital &h, QWidget *parent = nullptr);


private:
    Hospital hospital;
};

#endif
