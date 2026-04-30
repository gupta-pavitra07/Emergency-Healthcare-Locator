# Emergency Healthcare Locator
**Emergency Healthcare Locator** is a modern, intuitive macOS desktop application built with C++ and Qt6. It assists users during medical emergencies by automatically detecting their geographic location and instantly connecting them with the most relevant healthcare professionals and hospitals nearby based on the nature of the emergency.

## 🚀 Features

- **One-Click GPS Location Detection:** Integrates with system-level location services to instantly fetch precise user coordinates.
- **Smart Emergency Routing:** Analyzes the type of emergency (e.g., Heart Attack, Fracture) and intelligently filters specialized doctors.
- **Distance Calculation:** Utilizes the Haversine formula to compute accurate point-to-point distances between users and medical facilities.
- **Integrated Maps Navigation:** Generates immediate Google Maps directions to the nearest recommended hospital.
- **Detailed Directories:** Browse comprehensive doctor and hospital details including availability of ICU beds, ventilators, and ambulance services.
- **Clean Architecture:** Well-organized codebase cleanly separating source files, UI elements, and data assets.


## 🛠 Tech Stack

- **Language:** C++17
- **Framework:** Qt 6 (Widgets, Core, Gui, Network, Positioning)
- **Build System:** CMake
- **Data Storage:** Local CSV files

## 📂 Project Structure

```text
EmergencyHealthcareLocator/
├── src/                      # C++ Source and Header files
│   ├── main.cpp
│   ├── mainwindow.h/cpp
│   ├── doctorlistwindow.h/cpp
│   └── ...
├── resources/                # Project assets and data
│   ├── doctors.csv           # Doctor directory dataset
│   ├── hospitals.csv         # Hospital infrastructure dataset
│   ├── map.png               # Placeholder for map rendering
│   └── Info.plist            # macOS application bundle properties
├── CMakeLists.txt            # CMake build configuration
└── README.md                 # Project documentation
```

## ⚙️ Prerequisites

To build and run this project, you will need:
- macOS operating system
- [CMake](https://cmake.org/) (minimum version 3.16)
- [Qt 6](https://www.qt.io/) (installed via Homebrew: `brew install qt`)
- A modern C++ compiler (Apple Clang)

## 🏗 Build Instructions

1. **Clone the repository:**
   ```bash
   git clone https://github.com/yourusername/EmergencyHealthcareLocator.git
   cd EmergencyHealthcareLocator
   ```

2. **Configure the project with CMake:**
   Make sure the `CMAKE_PREFIX_PATH` in `CMakeLists.txt` correctly points to your Qt installation (default is `/opt/homebrew/opt/qt/lib/cmake`).
   ```bash
   mkdir build && cd build
   cmake ..
   ```

3. **Build the application:**
   ```bash
   make -j8
   ```

4. **Run the application:**
   On macOS, an app bundle is created. Run it using the `open` command:
   ```bash
   open EmergencyHealthcareLocator.app
   ```

## 🗺 Data Setup

The application reads from `doctors.csv` and `hospitals.csv` located in the `resources` directory. During the build process, CMake automatically copies these resources directly into the `.app` bundle under the `Contents/Resources` path.


## 📄 License

This project is licensed under the MIT License - see the `LICENSE` file for details.

---

