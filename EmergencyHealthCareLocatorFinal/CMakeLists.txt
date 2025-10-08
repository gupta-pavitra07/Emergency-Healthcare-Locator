cmake_minimum_required(VERSION 3.16)
project(EmergencyHealthcareLocator LANGUAGES CXX)

# ✅ Homebrew Qt path for Apple Silicon (ARM64)
set(CMAKE_PREFIX_PATH "/opt/homebrew/opt/qt/lib/cmake")

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui)

qt_standard_project_setup()

set(SOURCES
    main.cpp
    mainwindow.cpp
    navigationwindow.cpp
)

set(HEADERS
    mainwindow.h
    navigationwindow.h
)
qt_add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets Qt6::Core Qt6::Gui)
