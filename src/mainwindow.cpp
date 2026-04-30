#include "mainwindow.h"
#include "doctorlistwindow.h"
#include <QApplication> 
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFormLayout>
#include <QUrl>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    this->setStyleSheet("background-color: white;");
    QWidget *central = new QWidget(this);
    central->setStyleSheet("background-color: white;");
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(40, 25, 40, 25);
    mainLayout->setSpacing(12);

    // Title
    QLabel *title = new QLabel("Emergency Case Registration");
    title->setStyleSheet(
    "font-size: 28px; "
    "font-weight: bold; "
    "color: red;"
);
    title->setAlignment(Qt::AlignHCenter);
    mainLayout->addWidget(title);

    // ---------------- FORM LAYOUT ----------------
    QFormLayout *formLayout = new QFormLayout();
    formLayout->setSpacing(12);
    formLayout->setLabelAlignment(Qt::AlignLeft);

    // Name
    nameEdit = new QLineEdit();
    nameEdit->setStyleSheet(
    "color: black;"           // text color black
    "background-color: white;" // background white
    "padding: 6px; "
    "border: 2px solid black; "
    "border-radius: 5px;"
    "selection-background-color: lightgray;"
);
    nameEdit->setPlaceholderText("Enter your full name");
    nameEdit->setMinimumHeight(35);
    nameEdit->setMinimumWidth(250);
    formLayout->addRow("Full Name:", nameEdit);
QLabel *nameLabel = qobject_cast<QLabel*>(formLayout->labelForField(nameEdit));
if(nameLabel) nameLabel->setStyleSheet("color: black; font-weight: bold;");

    // Age
    ageEdit = new QLineEdit();
    ageEdit->setStyleSheet(
    "color: black;"           // text color black
    "background-color: white;" // background white
    "padding: 6px; "
    "border: 2px solid black; "
    "border-radius: 5px;"
    "selection-background-color: lightgray;"

);
    ageEdit->setPlaceholderText("Enter your age");
    ageEdit->setMinimumHeight(35);
    ageEdit->setMinimumWidth(250);
    formLayout->addRow("Age:", ageEdit);
QLabel *ageLabel = qobject_cast<QLabel*>(formLayout->labelForField(ageEdit));
if(ageLabel) ageLabel->setStyleSheet("color: black; font-weight: bold;");   

    // Contact
    contactEdit = new QLineEdit();
    contactEdit->setStyleSheet(
    "color: black;"           // text color black
    "background-color: white;" // background white
    "padding: 6px; "
    "border: 2px solid black; "
    "border-radius: 5px;"
    "selection-background-color: lightgray;"

);
    contactEdit->setPlaceholderText("Enter your contact number");
    contactEdit->setMinimumHeight(35);
    contactEdit->setMinimumWidth(250);
    formLayout->addRow("Contact:", contactEdit);
QLabel *contactLabel = qobject_cast<QLabel*>(formLayout->labelForField(contactEdit));
if(contactLabel) contactLabel->setStyleSheet("color: black; font-weight: bold;");


    // ---------------- EMERGENCY DROPDOWN ----------------
    emergencyBox = new QComboBox(this);
    emergencyBox->setStyleSheet(
    "color: black;"           // text color black
    "background-color: white;" // background white
    "padding: 6px; "
    "border: 2px solid black; "
    "border-radius: 5px;"
    "selection-background-color: lightgray;"
);
    emergencyBox->setEditable(true);
    emergencyBox->setFixedHeight(35);
    emergencyBox->setMinimumWidth(250);
    emergencyBox->addItem(""); // keeps blank initially
    emergencyBox->setCurrentIndex(0);

    emergencyBox->addItem("Heart Attack");
    emergencyBox->addItem("Cardiac Arrest");
    emergencyBox->addItem("Stroke");
    emergencyBox->addItem("Brain Injury");
    emergencyBox->addItem("Fracture");
    emergencyBox->addItem("Bone Injury");
    emergencyBox->addItem("Breathing Issues");
    emergencyBox->addItem("Fever");
    emergencyBox->addItem("Skin Allergy");
    emergencyBox->addItem("Pregnancy Related");
    emergencyBox->addItem("Child Fever");
    emergencyBox->addItem("Ear Pain");
    emergencyBox->addItem("Nose Bleeding");
    emergencyBox->addItem("Throat Infection");



    formLayout->addRow("Select Emergency:", emergencyBox);
QLabel *emergencyLabel = qobject_cast<QLabel*>(formLayout->labelForField(emergencyBox));
if(emergencyLabel) emergencyLabel->setStyleSheet("color: black; font-weight: bold;");


    // Add form to main layout
    mainLayout->addLayout(formLayout);

    // ---------------- GPS BUTTON ----------------
    autoLocationBtn = new QPushButton("Detect My GPS Location");
    autoLocationBtn->setStyleSheet(
    "QPushButton { background-color: red; color: white; font-weight: bold; border-radius: 5px; }"
    "QPushButton:hover { background-color: darkred; }"
);
    autoLocationBtn->setFixedHeight(35);
    mainLayout->addWidget(autoLocationBtn);

    // GPS status label
    locationLabel = new QLabel("Location not detected");
    locationLabel->setStyleSheet("color: black; font-weight: bold;"); // make it visible
    mainLayout->addWidget(locationLabel);

    // ---------------- REGISTER BUTTON ----------------
    registerBtn = new QPushButton("Register Emergency");
    registerBtn->setStyleSheet(
    "QPushButton { background-color: red; color: white; font-weight: bold; border-radius: 5px; }"
    "QPushButton:hover { background-color: darkred; }"
);
    registerBtn->setFixedHeight(40);
    mainLayout->addWidget(registerBtn);

    // ---------------- CONNECTIONS ----------------
    connect(autoLocationBtn, &QPushButton::clicked, this, &MainWindow::fetchUserLocation);
    connect(registerBtn, &QPushButton::clicked, this, &MainWindow::registerEmergency);




    // Load Data
    doctors.clear();
    hospitals.clear();

QString resourcesPath = QCoreApplication::applicationDirPath() + "/../Resources/";

if (!loadDoctors(resourcesPath + "doctors.csv")) {
    QMessageBox msgBox;
    msgBox.setWindowTitle("Data Missing");
    msgBox.setText("Could not load doctors.csv file.");
    msgBox.setStyleSheet(
        "QLabel{ color: black; }"             // text color
        "QMessageBox { background-color: white; }" // background
        "QPushButton { background-color: white; color: black; padding: 5px; border-radius: 5px; }"
        "QPushButton:hover { background-color: darkred; }"
    );
    msgBox.exec();
}

if (!loadHospitals(resourcesPath + "hospitals.csv")) {
    QMessageBox msgBox;
    msgBox.setWindowTitle("Data Missing");
    msgBox.setText("Could not load hospitals.csv file.");
    msgBox.setStyleSheet(
        "QLabel{ color: black; }"
        "QMessageBox { background-color: white; }"
        "QPushButton { background-color: white; color: black; padding: 5px; border-radius: 5px; }"
        "QPushButton:hover { background-color: darkred; }"
    );
    msgBox.exec();
}
}





void MainWindow::registerEmergency()
{
    QString name = nameEdit->text().trimmed();
    QString contact = contactEdit->text().trimmed();
    QString type = emergencyBox->currentText().trimmed();


    bool ageOk;
    int age = ageEdit->text().toInt(&ageOk);

    // Validate basic fields
if (name.isEmpty() || contact.isEmpty() || type.isEmpty() || !ageOk) {
    QMessageBox msgBox;
    msgBox.setWindowTitle("Invalid Input");
    msgBox.setText("Please fill all fields with proper data.");
    msgBox.setStyleSheet(
        "QLabel{ color: black; }"
        "QMessageBox { background-color: white; }"
        "QPushButton { background-color: white; color: black; padding: 5px; border-radius: 5px; }"
        "QPushButton:hover { background-color: darkred; }"
    );
    msgBox.exec();
    return;
}

// Ensure GPS is already detected
if (!haveLocation) {
    QMessageBox msgBox;
    msgBox.setWindowTitle("Location Missing");
    msgBox.setText("Please detect your GPS location first.");
    msgBox.setStyleSheet(
        "QLabel{ color: black; }"
        "QMessageBox { background-color: white; }"
        "QPushButton { background-color: white; color: black; padding: 5px; border-radius: 5px; }"
        "QPushButton:hover { background-color: darkred; }"
    );
    msgBox.exec();
    return;
}


    // ✅ Do NOT reassign lat/lon — it overwrites correct GPS values.
    // ✅ Instead, fill the remaining fields ONLY.
    registeredCase.name = name;
    registeredCase.age = age;
    registeredCase.contact = contact;
    registeredCase.emergencyType = type;

    // GPS values are already set inside onGpsPositionUpdated()

    emergencyCases.append(registeredCase);
    hasRegisteredCase = true;

QMessageBox msgBox;
msgBox.setWindowTitle("Emergency Registered");
msgBox.setText(QString("Registered for %1 (%2 yrs)\nType: %3\nGPS: (%4, %5)")
               .arg(name).arg(age).arg(type)
               .arg(registeredCase.latitude, 0, 'f', 6)
               .arg(registeredCase.longitude, 0, 'f', 6)) ;
msgBox.setStyleSheet(
    "QLabel{color: black; font-weight: bold;}"           // Make text visible
    "QMessageBox{background-color: white;}"             // White popup background
    "QPushButton{background-color: white; color: black; font-weight: bold; border-radius: 5px;}" // Button style
    "QPushButton:hover{background-color: darkred;}"     // Hover effect
);
msgBox.exec();


QString emergency = registeredCase.emergencyType.trimmed().toLower();
QString requiredSpecialty;

/* --- CARDIOLOGIST --- */
if (emergency.contains("heart") ||
    emergency.contains("cardiac") ||
    emergency.contains("attack") ||
    emergency.contains("cardio"))
{
    requiredSpecialty = "Cardiologist";
}

/* --- NEUROLOGIST --- */
else if (emergency.contains("stroke") ||
         emergency.contains("brain") ||
         emergency.contains("neuro"))
{
    requiredSpecialty = "Neurologist";
}

/* --- ORTHOPEDIC --- */
else if (emergency.contains("fracture") ||
         emergency.contains("bone") ||
         emergency.contains("ortho"))
{
    requiredSpecialty = "Orthopedic";
}

/* --- PEDIATRICIAN --- */
else if (emergency.contains("child") ||
         emergency.contains("kid") ||
         emergency.contains("pediatric"))
{
    requiredSpecialty = "Pediatrician";
}

/* --- DERMATOLOGIST --- */
else if (emergency.contains("skin") ||
         emergency.contains("derma") ||
         emergency.contains("rash"))
{
    requiredSpecialty = "Dermatologist";
}

/* --- GENERAL PHYSICIAN --- */
else if (emergency.contains("fever") ||
         emergency.contains("cold") ||
         emergency.contains("general") ||
         emergency.contains("breathing"))
{
    requiredSpecialty = "General Physician";
}

/* --- GYNECOLOGIST --- */
else if (emergency.contains("preg") ||
         emergency.contains("gyne") ||
         emergency.contains("women"))
{
    requiredSpecialty = "Gynecologist";
}

/* --- ENT SPECIALIST --- */
else if (emergency.contains("ear") ||
         emergency.contains("nose") ||
         emergency.contains("throat") ||
         emergency.contains("ent"))
{
    requiredSpecialty = "ENT Specialist";
}
else
{
    requiredSpecialty = "";   // fallback: show all
}


/* -------- FILTERING USING SPECIALTY -------- */
QVector<Doctor> filtered;

for (const Doctor &d : doctors) {
    if (requiredSpecialty.isEmpty() ||
        d.specialty.compare(requiredSpecialty, Qt::CaseInsensitive) == 0) 
    {
        filtered.append(d);
    }
}



// OPEN DOCTOR LIST WINDOW WITH FILTERED DOCTORS
DoctorListWindow *win = new DoctorListWindow(filtered, hospitals, registeredCase);
win->show();
this->hide();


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

        QStringList parts = line.split(',', Qt::SkipEmptyParts);
        if (parts.size() < 8) continue;

        Doctor d;
        d.name = parts[0].trimmed();
        d.specialty = parts[1].trimmed();
        d.hospital = parts[2].trimmed();
        d.contact = parts[3].trimmed();

        bool latOk = false, lonOk = false;
        d.latitude = parts[4].trimmed().toDouble(&latOk);
        d.longitude = parts[5].trimmed().toDouble(&lonOk);
        d.experience = parts[6].trimmed();
        d.fees = parts[7].trimmed();


        if (!latOk || !lonOk) {
            qWarning() << "Invalid coordinates for doctor:" << d.name << parts[4] << parts[5];
            continue;
        }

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

        QStringList parts = line.split(',', Qt::SkipEmptyParts);
        if (parts.size() < 5) continue;

        Hospital h;
        h.name = parts[0].trimmed();
        h.beds = parts[1].trimmed().toInt();
        h.icu = parts[2].trimmed().toInt();
        h.ventilators = parts[3].trimmed().toInt();
        h.ambulance = parts[4].trimmed();

        hospitals.append(h);
    }

    file.close();
    return !hospitals.isEmpty();
}




void MainWindow::fetchUserLocation()
{
    autoLocationBtn->setEnabled(false);
    locationLabel->setText("Detecting GPS location...");
    locationLabel->setStyleSheet("color: black; font-weight: bold;"); // Make it visible

    if (!geoSource) {
        geoSource = QGeoPositionInfoSource::createDefaultSource(this);
    }

    if (!geoSource) {
        QMessageBox msgBox;
        msgBox.setWindowTitle("GPS Error");
        msgBox.setText("GPS not available on this device.");
        msgBox.setStyleSheet(
            "QLabel{color: black;}"
            "QMessageBox{background-color: white;}"
        "QPushButton{background-color: white; color: black; font-weight: bold; border-radius: 2px;border: 2px solid black;}"
        "QPushButton:hover{background-color: grey;}"
        );
        msgBox.exec();
        autoLocationBtn->setEnabled(true);
        return;
    }

    connect(geoSource, &QGeoPositionInfoSource::positionUpdated,
            this, &MainWindow::onGpsPositionUpdated,
            Qt::UniqueConnection);

    connect(geoSource, &QGeoPositionInfoSource::errorOccurred,
            this, &MainWindow::onPositionError,
            Qt::UniqueConnection);

    geoSource->setUpdateInterval(2000);
    geoSource->startUpdates();
}


void MainWindow::onGpsPositionUpdated(const QGeoPositionInfo &info)
{
    geoSource->stopUpdates();

    double lat = info.coordinate().latitude();
    double lon = info.coordinate().longitude();

    registeredCase.latitude = lat;
    registeredCase.longitude = lon;
    haveLocation = true;

    locationLabel->setText(
        QString("GPS: %1, %2").arg(lat, 0, 'f', 6).arg(lon, 0, 'f', 6)
    );
    locationLabel->setStyleSheet("color: black; font-weight: bold;"); // Make it visible

    QMessageBox msgBox;
    msgBox.setWindowTitle("Location Detected");
    msgBox.setText(QString("Accurate GPS location:\n%1, %2")
                   .arg(lat, 0, 'f', 6)
                   .arg(lon, 0, 'f', 6));
    msgBox.setStyleSheet(
        "QLabel{color: black;}"
        "QMessageBox{background-color: white;}"
        "QPushButton{background-color: white; color: black; font-weight: bold; border-radius: 2px;border: 2px solid black;}"
        "QPushButton:hover{background-color: grey;}"
    );
    msgBox.exec();

    autoLocationBtn->setEnabled(true);
}


void MainWindow::onPositionError(QGeoPositionInfoSource::Error error)
{
    if (haveLocation)
        return;

    QMessageBox msgBox;
    msgBox.setStyleSheet(
        "QLabel{color: black;}"
        "QMessageBox{background-color: white;}"
        "QPushButton{background-color: white; color: black; font-weight: bold; border-radius: 2px;border: 2px solid black;}"
        "QPushButton:hover{background-color: grey;}"
    );

    if (error == QGeoPositionInfoSource::AccessError)
    {
        msgBox.setWindowTitle("Location Permission Required");
        msgBox.setText(
            "Please enable Location Services for this app:\n\n"
            "System Settings → Privacy and Security → Location Services\n"
            "→ Enable 'EmergencyHealthcareLocator'");
        msgBox.exec();
        autoLocationBtn->setEnabled(true);
        return;
    }

    msgBox.setWindowTitle("GPS Error");
    msgBox.setText("Unable to obtain GPS coordinates.");
    msgBox.exec();
    autoLocationBtn->setEnabled(true);
}



