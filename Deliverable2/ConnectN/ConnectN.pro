QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17


SOURCES += \
    main.cpp \
    mainwindow.cpp \
    connectboard.cpp \
    tile.cpp \
    player.cpp \
    enterdiskcountdialog.cpp

HEADERS += \
    mainwindow.h \
    connectboard.h \
    tile.h \
    player.h \
    enterdiskcountdialog.h

FORMS += \
    mainwindow.ui \
    enterdiskcountdialog.ui


qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
