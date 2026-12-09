QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    can.cpp \
    main.cpp \
    mainwindow.cpp \
    mux.cpp \
    tcpsocketclient.cpp

HEADERS += \
    can.h \
    infosCarte.h \
    mainwindow.h \
    mux.h \
    muxdll_635/refmux.h \
    tcpsocketclient.h

FORMS += \
    mainwindow.ui


win32: LIBS += -L$$PWD/muxdll_635/x64/ -lMuxDLL

INCLUDEPATH += $$PWD/.
DEPENDPATH += $$PWD/.
