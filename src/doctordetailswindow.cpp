#include "doctordetailswindow.h"
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QGuiApplication>
#include <QScreen>

DoctorDetailsWindow::DoctorDetailsWindow(const Doctor &d, QWidget *parent)
    : QWidget(parent)
{
    this->setFixedSize(700, 400);
    this->move(QGuiApplication::primaryScreen()->geometry().center() - this->rect().center());

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    this->setStyleSheet("background-color: white;");
    mainLayout->setContentsMargins(10,10,10,10);
    mainLayout->setSpacing(10);

    // --- Heading ---
    QLabel *heading = new QLabel("Doctor Details");
    heading->setStyleSheet(
    "background-color: red;"
    "color: white;"
    "font-weight: bold;"
    "padding: 5px;"
    "border-radius: 5px;"
);
heading->setAlignment(Qt::AlignCenter);
    QFont headingFont;
    headingFont.setPointSize(16);
    headingFont.setBold(true);
    heading->setFont(headingFont);
    heading->setAlignment(Qt::AlignHCenter);
    mainLayout->addWidget(heading);

    // --- Table-like layout ---
    QTableWidget *table = new QTableWidget(6, 2); // 6 fields now
    table->horizontalHeader()->setStyleSheet(
    "QHeaderView::section {"
    "background-color: red;"
    "color: white;"
    "font-weight: bold;"
    "font-size: 14px;"
    "}"
);
    table->setHorizontalHeaderLabels({"Field", "Details"});
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionMode(QAbstractItemView::NoSelection);

    table->setItem(0, 0, new QTableWidgetItem("Name"));
    table->setItem(0, 1, new QTableWidgetItem(d.name));

    table->setItem(1, 0, new QTableWidgetItem("Specialty"));
    table->setItem(1, 1, new QTableWidgetItem(d.specialty));

    table->setItem(2, 0, new QTableWidgetItem("Hospital"));
    table->setItem(2, 1, new QTableWidgetItem(d.hospital));

    table->setItem(3, 0, new QTableWidgetItem("Contact"));
    table->setItem(3, 1, new QTableWidgetItem(d.contact));

    table->setItem(4, 0, new QTableWidgetItem("Experience(years)"));
    table->setItem(4, 1, new QTableWidgetItem(d.experience));

    table->setItem(5, 0, new QTableWidgetItem("Fees"));
    table->setItem(5, 1, new QTableWidgetItem("₹" + d.fees));
    // --- After setting all items ---
    table->setShowGrid(true);
    table->setGridStyle(Qt::SolidLine);
for(int row = 0; row < table->rowCount(); ++row) {
    for(int col = 0; col < table->columnCount(); ++col) {
        table->item(row, col)->setTextAlignment(Qt::AlignCenter);
        table->item(row, col)->setForeground(Qt::black);
    }
}

    mainLayout->addWidget(table);

    // --- Back Button ---
    QPushButton *backBtn = new QPushButton("Back");
    backBtn->setStyleSheet(
    "background-color: white;"  // button background
    "color: black;"              // button text color
    "font-weight: bold;"
    "padding: 5px 10px;"
    "border-radius: 5px;"
);
    backBtn->setFixedWidth(100);
    mainLayout->addWidget(backBtn, 0, Qt::AlignLeft);

    connect(backBtn, &QPushButton::clicked, this, &QWidget::close);
}

void DoctorDetailsWindow::goBack() {
    close();
}



