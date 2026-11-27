# ASCII-path qmake project for Qt 5.12 on Windows.
# The source project remains in the original folder; this wrapper points to it
# through the ASCII junction C:\Users\Lenovo\QtWork\QT3.

QT += core gui widgets sql
CONFIG += c++17

TEMPLATE = app
TARGET = HospitalManager
CODECFORSRC = UTF-8

PROJECT_ROOT = $$PWD/../QT3
DESTDIR = $$PROJECT_ROOT/bin
INCLUDEPATH += $$PROJECT_ROOT

win32-g++ {
    QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8
}

SOURCES += \
    $$PROJECT_ROOT/database.cpp \
    $$PROJECT_ROOT/homepage.cpp \
    $$PROJECT_ROOT/loginpage.cpp \
    $$PROJECT_ROOT/logpage.cpp \
    $$PROJECT_ROOT/main.cpp \
    $$PROJECT_ROOT/mainwindow.cpp \
    $$PROJECT_ROOT/patientdialog.cpp \
    $$PROJECT_ROOT/patientmodel.cpp \
    $$PROJECT_ROOT/patientpage.cpp

HEADERS += \
    $$PROJECT_ROOT/appconfig.h \
    $$PROJECT_ROOT/database.h \
    $$PROJECT_ROOT/homepage.h \
    $$PROJECT_ROOT/loginpage.h \
    $$PROJECT_ROOT/logpage.h \
    $$PROJECT_ROOT/mainwindow.h \
    $$PROJECT_ROOT/patientdialog.h \
    $$PROJECT_ROOT/patientmodel.h \
    $$PROJECT_ROOT/patientpage.h \
    $$PROJECT_ROOT/theme.h
