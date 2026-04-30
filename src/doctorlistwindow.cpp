#include "doctorlistwindow.h"
#include <QGuiApplication>
#include <QScreen>

DoctorListWindow::DoctorListWindow(const QVector<Doctor> &docs,
                                   const QVector<Hospital> &hosp,
                                   const EmergencyCase &ecase,
                                   QWidget *parent)
    : QWidget(parent), doctors(docs), hospitals(hosp), currentCase(ecase)
{
    this->resize(700, 400);
    this->move(QGuiApplication::primaryScreen()->geometry().center() - this->rect().center());
    QVBoxLayout *layout = new QVBoxLayout(this);

    table = new QTableWidget();
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({"Name","Specialty","Hospital","Contact","Distance"});
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setStyleSheet(
    "QTableWidget {"
    "  background-color: white;"         
    "  gridline-color: black;"
    "   color: black;"           
    "}"
    "QHeaderView::section {"
    "  background-color: red;"           
    "  color: white;"                    
    "  font-weight: bold;"
    "  padding: 4px;"
    "}"
    "QTableWidget::item:selected {"
    " color: black;"
    "background-color: lightgray;"              
    "}"
);

// Show grid
table->setShowGrid(true);
table->setGridStyle(Qt::SolidLine);

// --- Calculate distances and store with doctor ---
// store in member `displayed` so handlers use the same order
displayed.clear();
for (const Doctor &d : doctors) {
    double dist = MainWindow::haversine(currentCase.latitude, currentCase.longitude, d.latitude, d.longitude);
    displayed.append({d, dist});
}

// --- Sort by distance ascending (nearest first) ---
std::sort(displayed.begin(), displayed.end(), [](const QPair<Doctor,double> &a, const QPair<Doctor,double> &b) {
    return a.second < b.second;
});

    table->setRowCount(displayed.size());

    // --- Populate table with sorted data ---
    for (int i = 0; i < displayed.size(); i++) {
        const Doctor &d = displayed[i].first;
        double dist = displayed[i].second;
    QTableWidgetItem *item0 = new QTableWidgetItem(d.name);
    QTableWidgetItem *item1 = new QTableWidgetItem(d.specialty);
    QTableWidgetItem *item2 = new QTableWidgetItem(d.hospital);
    QTableWidgetItem *item3 = new QTableWidgetItem(d.contact);
    QTableWidgetItem *item4 = new QTableWidgetItem(QString::number(dist,'f',2));

    // Center alignment
    item0->setTextAlignment(Qt::AlignCenter);
    item1->setTextAlignment(Qt::AlignCenter);
    item2->setTextAlignment(Qt::AlignCenter);
    item3->setTextAlignment(Qt::AlignCenter);
    item4->setTextAlignment(Qt::AlignCenter);

    table->setItem(i, 0, item0);
    table->setItem(i, 1, item1);
    table->setItem(i, 2, item2);
    table->setItem(i, 3, item3);
    table->setItem(i, 4, item4);


    }

    // --- Buttons ---
    btnDoctorDetails = new QPushButton("View Doctor Details");
    btnDoctorDetails->setFixedSize(130, 42);
    btnDoctorDetails->setStyleSheet(
    "QPushButton {"
    "  background-color: red;"    // red background
    "  color: white;"             // white text
    "  font-weight: bold;"        // bold text
    "  border-radius: 2px;"       // rounded corners
    "}"
    "QPushButton:hover {"
    "  background-color: darkred;" // darker red on hover
    "}"
);
    btnHospitalDetails = new QPushButton("View Hospital Details");
    btnHospitalDetails->setFixedSize(138, 42);
    // Set the theme with red background, white text, bold font, rounded corners
    btnHospitalDetails->setStyleSheet(
    "QPushButton {"
    "  background-color: red;"    // red background
    "  color: white;"             // white text
    "  font-weight: bold;"        // bold text
    "  border-radius: 2px;"       // rounded corners
    "}"
    "QPushButton:hover {"
    "  background-color: darkred;" // darker red on hover
    "}"
);
    btnFindRoute = new QPushButton("Get Directions");  // renamed button
    btnFindRoute->setFixedSize(130, 42);
    // Set the theme with red background, white text, bold font, rounded corners
btnFindRoute->setStyleSheet(
    "QPushButton {"
    "  background-color: red;"    // red background
    "  color: white;"             // white text
    "  font-weight: bold;"        // bold text
    "  border-radius: 2px;"       // rounded corners
    "}"
    "QPushButton:hover {"
    "  background-color: darkred;" // darker red on hover
    "}"
);

    connect(btnDoctorDetails, &QPushButton::clicked, this, &DoctorListWindow::onViewDoctor);
    connect(btnHospitalDetails, &QPushButton::clicked, this, &DoctorListWindow::onViewHospital);
    connect(btnFindRoute, &QPushButton::clicked, this, &DoctorListWindow::onFindRoute);

    layout->addWidget(table);

    QHBoxLayout *buttonRow = new QHBoxLayout();
    buttonRow->addWidget(btnDoctorDetails);
    buttonRow->addWidget(btnHospitalDetails);
    buttonRow->addWidget(btnFindRoute);
    layout->addLayout(buttonRow);
}


int DoctorListWindow::getSelectedRow() {
    int row = table->currentRow();
    if (row < 0) {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("No selection");
        msgBox.setText("Please select a doctor first");
        msgBox.setIcon(QMessageBox::Warning);

        // Style the message box
        msgBox.setStyleSheet(
            "QLabel{ color: black; font-size: 14px; }"
            "QPushButton { background-color: red; color: white; font-weight: bold; padding: 5px; border-radius: 3px; }"
            "QPushButton:hover { background-color: darkred; }"
        );

        msgBox.exec();
    }
    return row;
}

void DoctorListWindow::onViewDoctor() {
    int row = getSelectedRow();
    if (row < 0) return;

    Doctor d = displayed[row].first;

    DoctorDetailsWindow *win = new DoctorDetailsWindow(d);
win->show();  // normal window
win->setWindowModality(Qt::ApplicationModal);
}

void DoctorListWindow::onViewHospital() {
    int row = getSelectedRow();
    if (row < 0) return;


    QString hospName = displayed[row].first.hospital.trimmed();

    for (const Hospital &h : hospitals) {
        if (h.name.compare(hospName, Qt::CaseInsensitive) == 0) {
            HospitalDetailsWindow *win = new HospitalDetailsWindow(h);
win->show();  // normal window
win->setWindowModality(Qt::ApplicationModal);
            return;
        }
    }
}

void DoctorListWindow::onFindRoute() {
    int row = getSelectedRow();
    if (row < 0) return;

    Doctor d = displayed[row].first;

    double dist = displayed[row].second;

    NavigationWindow *nav = new NavigationWindow(
        d.hospital, dist,
        currentCase.latitude, currentCase.longitude,
        d.latitude, d.longitude
    );
    nav->show();
}
