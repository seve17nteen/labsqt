QT += widgets svg
CONFIG += c++17
linux {
    QT += dbus
    DEFINES += USE_DBUS_NOTIFICATIONS
}
SOURCES += main.cpp mainwindow.cpp platformservices.cpp
HEADERS += mainwindow.h platformservices.h
RESOURCES += resources.qrc
