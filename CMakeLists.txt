cmake_minimum_required(VERSION 3.16)
project(EmergencyHealthcareLocator LANGUAGES CXX)

# Homebrew Qt path (adjust if needed)
set(CMAKE_PREFIX_PATH "/opt/homebrew/opt/qt/lib/cmake")

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui Network Positioning)

qt_standard_project_setup()

# -------------------------
# SOURCE FILES
# -------------------------
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/navigationwindow.cpp
    src/doctorlistwindow.cpp
    src/doctordetailswindow.cpp
    src/hospitaldetailswindow.cpp
)

set(HEADERS
    src/mainwindow.h
    src/navigationwindow.h
    src/doctorlistwindow.h
    src/doctordetailswindow.h
    src/hospitaldetailswindow.h
)

# -------------------------
# EXECUTABLE (macOS bundle)
# -------------------------
qt_add_executable(EmergencyHealthcareLocator
    MACOSX_BUNDLE
    ${SOURCES}
    ${HEADERS}
)

set_target_properties(EmergencyHealthcareLocator PROPERTIES
    MACOSX_BUNDLE TRUE
)

# -------------------------
# LINK QT MODULES
# -------------------------
target_link_libraries(EmergencyHealthcareLocator PRIVATE
    Qt6::Widgets
    Qt6::Core
    Qt6::Gui
    Qt6::Network
    Qt6::Positioning
)

# -------------------------
# INFO.PLIST
# -------------------------
set(MY_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/resources/Info.plist)
set_target_properties(EmergencyHealthcareLocator PROPERTIES
    MACOSX_BUNDLE_INFO_PLIST "${MY_PLIST}"
)

# -------------------------
# COPY RESOURCE FILES INTO APP BUNDLE
# -------------------------
set(RESOURCE_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/resources/doctors.csv
    ${CMAKE_CURRENT_SOURCE_DIR}/resources/hospitals.csv
    ${CMAKE_CURRENT_SOURCE_DIR}/resources/map.png
)

add_custom_command(TARGET EmergencyHealthcareLocator POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_BUNDLE_CONTENT_DIR:EmergencyHealthcareLocator>/Resources"
)

foreach(_res ${RESOURCE_FILES})
    add_custom_command(TARGET EmergencyHealthcareLocator POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${_res}"
            "$<TARGET_BUNDLE_CONTENT_DIR:EmergencyHealthcareLocator>/Resources/"
    )
endforeach()

