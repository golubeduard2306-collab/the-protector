QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    chooselevelegyptmenu.cpp \
    chooseworldmenu.cpp \
    gameegypt.cpp \
    lostmenustory.cpp \
    main.cpp \
    pausemenu.cpp \
    playmenu.cpp \
    savemenu.cpp \
    settingsmenu.cpp \
    startmenu.cpp \
    upgrademenu.cpp \
    viewmanager.cpp \
    winmenu.cpp

HEADERS += \
    chooselevelegyptmenu.h \
    chooseworldmenu.h \
    gameegypt.h \
    lostmenustory.h \
    pausemenu.h \
    playmenu.h \
    savemenu.h \
    settingsmenu.h \
    startmenu.h \
    upgrademenu.h \
    viewmanager.h \
    winmenu.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    ressources.qrc
