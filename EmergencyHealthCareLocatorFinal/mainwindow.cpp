#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    QLabel *title = new QLabel("<h2>Emergency Case Registration</h2>");
    mainLayout->addWidget(title);

    nameEdit = new QLineEdit();
    nameEdit->setPlaceholderText("Enter your full name");

    ageEdit = new QLineEdit();
    ageEdit->setPlaceholderText("Enter your age");

    contactEdit = new QLineEdit();
    contactEdit->setPlaceholderText("Enter your contact number");

    emergencyTypeEdit = new QLineEdit();
    emergencyTypeEdit->setPlaceholderText("Emergency type (e.g., Cardiac, Accident)");

    latEdit = new QLineEdit();
    latEdit->setPlaceholderText("Enter latitude (e.g., 30.3165)");

    lonEdit = new QLineEdit();
    lonEdit->setPlaceholderText("Enter longitude (e.g., 78.0322)");

    registerBtn = new QPushButton("Register Emergency");
    connect(registerBtn, &QPushButton::clicked, this, &MainWindow::registerEmergency);

    mainLayout->addWidget(nameEdit);
    mainLayout->addWidget(ageEdit);
    mainLayout->addWidget(contactEdit);
    mainLayout->addWidget(emergencyTypeEdit);
    mainLayout->addWidget(latEdit);
    mainLayout->addWidget(lonEdit);
    mainLayout->addWidget(registerBtn);

    // Doctor Table
    doctorTable = new QTableWidget();
    doctorTable->setColumnCount(5);
    QStringList headers = {"Doctor Name", "Specialty", "Hospital", "Contact", "Distance (km)"};
    doctorTable->setHorizontalHeaderLabels(headers);
    doctorTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    doctorTable->setVisible(false);
    connect(doctorTable, &QTableWidget::cellClicked, this, &MainWindow::onDoctorSelected);

    mainLayout->addWidget(doctorTable);


    if (!loadDoctors("doctors.csv")) {
        QMessageBox::warning(this, "Data Missing", "Could not load doctors.csv file.");
    }

if (!loadDoctors("doctors.csv")) {
    QMessageBox::warning(this, "Data Missing", "Could not load doctors.csv file.");
}


if (!loadHospitals("hospitals.csv")) {
    QMessageBox::warning(this, "Data Missing", "Could not load hospitals.csv file.");
}
}


void MainWindow::registerEmergency()
{
    QString name = nameEdit->text().trimmed();
    QString contact = contactEdit->text().trimmed();
    QString type = emergencyTypeEdit->text().trimmed();
    bool ageOk = false, latOk = false, lonOk = false;

    int age = ageEdit->text().toInt(&ageOk);
    double lat = latEdit->text().toDouble(&latOk);
    double lon = lonEdit->text().toDouble(&lonOk);

    if (name.isEmpty() || contact.isEmpty() || type.isEmpty() || !ageOk || !latOk || !lonOk) {
        QMessageBox::warning(this, "Invalid Input", "Please fill all fields with valid data.");
        return;
    }

    // Store the registered emergency case globally
    registeredCase = EmergencyCase { name, age, contact, type, lat, lon };
    emergencyCases.append(registeredCase);

    QMessageBox::information(this, "Emergency Registered",
                             QString("Emergency registered for %1 (%2 years)\nType: %3\nLocation: (%4, %5)")
                             .arg(name).arg(age).arg(type)
                             .arg(lat, 0, 'f', 6).arg(lon, 0, 'f', 6));

    // Make doctor table visible and display filtered doctors
    doctorTable->setVisible(true);
    showDoctors(registeredCase.emergencyType, registeredCase.latitude, registeredCase.longitude);
}


bool MainWindow::loadDoctors(const QString &path)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&f);
    bool first = true;
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        if (first) { first = false; continue; }

        QStringList parts = line.split(',');
        if (parts.size() < 6) continue;

        Doctor d;
        d.name = parts[0].trimmed();
        d.specialty = parts[1].trimmed();
        d.hospital = parts[2].trimmed();
        d.contact = parts[3].trimmed();
    d.latitude = parts[4].trimmed().toDouble();
    d.longitude = parts[5].trimmed().toDouble();


        doctors.append(d);
    }
    f.close();
    return !doctors.isEmpty();
}

double MainWindow::haversine(double lat1, double lon1, double lat2, double lon2)
{
    const double R = 6371.0;
    double dLat = qDegreesToRadians(lat2 - lat1);
    double dLon = qDegreesToRadians(lon2 - lon1);
    double a = qSin(dLat/2)*qSin(dLat/2) +
               qCos(qDegreesToRadians(lat1)) * qCos(qDegreesToRadians(lat2)) *
               qSin(dLon/2)*qSin(dLon/2);
    double c = 2 * qAsin(qSqrt(a));
    return R * c;
}

void MainWindow::showDoctors(const QString &emergencyType, double userLat, double userLon)
{
    doctorTable->clearContents();
    doctorTable->setRowCount(0);
    doctorTable->setVisible(true);

    // Filter doctors by matching specialty
    QVector<QPair<Doctor, double>> filtered;
    for (const Doctor &d : doctors) {
        QString eType = emergencyType.toLower();
        QString spec = d.specialty.toLower();

if ((eType.contains("cardiac") && spec.contains("cardio")) ||
    (eType.contains("cardio") && spec.contains("cardio")) ||
    (eType.contains("heart") && spec.contains("cardio")) ||
    (eType.contains("accident") && spec.contains("ortho")) ||
    (eType.contains("bone") && spec.contains("ortho")) ||
    (eType.contains("neuro") && spec.contains("neuro")) ||
    (eType.contains("general") && spec.contains("physician")) ||
    spec.contains(eType))
{
    double dist = haversine(userLat, userLon, d.latitude, d.longitude);
    filtered.append({d, dist});
}
    }

    if (filtered.isEmpty()) {
        QMessageBox::information(this, "No Doctors Found",
                                 "No doctors available for this emergency type in Dehradun.");
        doctorTable->clearContents();
        doctorTable->setRowCount(0);
        return;
    }

    // Find nearest doctor
    double minDist = 1e18;
    int nearestIdx = -1;
    for (int i = 0; i < filtered.size(); ++i) {
        if (filtered[i].second < minDist) {
            minDist = filtered[i].second;
            nearestIdx = i;
        }
    }

    doctorTable->setRowCount(filtered.size());
    for (int r = 0; r < filtered.size(); ++r) {
        const Doctor &d = filtered[r].first;
        double dist = filtered[r].second;

        doctorTable->setItem(r, 0, new QTableWidgetItem(d.name));
        doctorTable->setItem(r, 1, new QTableWidgetItem(d.specialty));
        doctorTable->setItem(r, 2, new QTableWidgetItem(d.hospital));
        doctorTable->setItem(r, 3, new QTableWidgetItem(d.contact));
        doctorTable->setItem(r, 4, new QTableWidgetItem(QString::number(dist, 'f', 2)));



        // Highlight nearest doctor
        if (r == nearestIdx) {
            for (int c = 0; c < 5; ++c)
                doctorTable->item(r, c)->setBackground(Qt::yellow);
        }
    }
}


bool MainWindow::loadHospitals(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);
    bool firstLine = true;

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        if (firstLine) { firstLine = false; continue; } // skip header

        QStringList parts = line.split(',');
        if (parts.size() < 5) continue;

        Hospital h;
        h.name = parts[0].trimmed();
        h.beds = parts[1].toInt();
        h.icu = parts[2].toInt();
        h.ventilators = parts[3].toInt();
        h.ambulance = parts[4].trimmed();

        hospitals.append(h);
    }

    file.close();
    return !hospitals.isEmpty();
}

void MainWindow::showHospitalInfo(const QString &hospitalName)
{
    for (const Hospital &h : hospitals) {
        if (h.name.compare(hospitalName, Qt::CaseInsensitive) == 0) {
            QString info = QString(
                "<b>%1</b><br>"
                "Beds Available: %2<br>"
                "ICU Beds: %3<br>"
                "Ventilators: %4<br>"
                "Ambulance Service: %5")
                .arg(h.name)
                .arg(h.beds)
                .arg(h.icu)
                .arg(h.ventilators)
                .arg(h.ambulance);

            QMessageBox::information(this, "Hospital Details", info);
            return;
        }
    }
    QMessageBox::warning(this, "Not Found", "No hospital details available for this doctor.");
}
void MainWindow::onDoctorSelected(int row, int /*column*/)
{
    if (row < 0 || row >= doctors.size()) return;

    const Doctor &d = doctors[row];
    lastSelectedDoctorIndex = row;

    // Show hospital details popup
    showHospitalInfo(d.hospital);

    // Calculate distance from registered user location
    double dist = haversine(registeredCase.latitude, registeredCase.longitude,
                            d.latitude, d.longitude);

    // Open navigation window with correct coordinates
    NavigationWindow *nav = new NavigationWindow(d.hospital, dist,
                                                 registeredCase.latitude,
                                                 registeredCase.longitude,
                                                 d.latitude, d.longitude);
    nav->show();
}




