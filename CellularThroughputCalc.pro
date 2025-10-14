QT += core gui widgets

CONFIG += c++17
TARGET = CellularThroughputCalc
TEMPLATE = app

greaterThan(QT_MAJOR_VERSION, 5): QT += openglwidgets

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    appconfig.cpp \
    calc4gwidget.cpp \
    calc5gwidget.cpp \
    carrierrow4g.cpp \
    carrierrow5g.cpp \
    main.cpp \
    mainwindow.cpp \
    utils.cpp

HEADERS += \
    appconfig.h \
    calc4gwidget.h \
    calc5gwidget.h \
    carrierrow4g.h \
    carrierrow5g.h \
    mainwindow.h \
    utils.h

FORMS += \
    calc4gwidget.ui \
    calc5gwidget.ui \
    carrierrow4g.ui \
    carrierrow5g.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += resources.qrc
win32: RC_ICONS = res/icon.ico
macx: ICON = res/icon.icns
android: {
    ANDROID_PACKAGE_SOURCE_DIR = $$PWD/res/android
}
