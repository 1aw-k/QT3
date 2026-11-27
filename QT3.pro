QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = HospitalManager
DESTDIR = $$PWD/bin
CODECFORSRC = UTF-8

win32-g++ {
    QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8
}

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    database.cpp \
    homepage.cpp \
    loginpage.cpp \
    logpage.cpp \
    main.cpp \
    mainwindow.cpp \
    patientdialog.cpp \
    patientmodel.cpp \
    patientpage.cpp

HEADERS += \
    appconfig.h \
    database.h \
    homepage.h \
    loginpage.h \
    logpage.h \
    mainwindow.h \
    patientdialog.h \
    patientmodel.h \
    patientpage.h \
    theme.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
