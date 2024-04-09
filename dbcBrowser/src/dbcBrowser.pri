#-------------------------------------------------
#
# Project created by QtCreator 2016-07-28T12:46:42
#
#-------------------------------------------------

QT       += core gui xml

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG(release, debug|release): {
    DEFINES += F_NO_DEBUG
    #DEFINES += F_ENABLE_TRACEFILE
    # We add debug info in release f/w so that we can get dig crash issues
    # the release bin should be stripped after "objdump -S"
    QMAKE_CXXFLAGS_RELEASE += -g
    # prevent from linker strip(no '-s'), default is '-Wl,-s,--relax,--gc-sections'
    QMAKE_LFLAGS_RELEASE =
}

CONFIG(debug, debug|release): {
    DEFINES += F_DISABLE_CRASHDUMP
}

macx {
    # mac only
}
unix:!macx{
    # linux only
}
win32 {
    # windows only
    #QMAKE_CXXFLAGS += -march=i686
}

APP_SRCPATH = $$PWD
APP_INCPATH = $$PWD

SOURCES += \
    $$APP_SRCPATH/main.cpp \
    $$APP_SRCPATH/mainwindow.cpp \
    $$APP_SRCPATH/dbwindow.cpp \
    $$APP_SRCPATH/dbcport.cpp \
    $$APP_SRCPATH/gbldata.cpp \
    $$APP_SRCPATH/dialog_network.cpp \
    $$APP_SRCPATH/deltamodel.cpp \
    $$APP_SRCPATH/dialog_message.cpp \
    $$APP_SRCPATH/dialog_signal.cpp \
    $$APP_SRCPATH/ccrashstack.cpp \
    $$APP_SRCPATH/dialog_ecu_ecu.cpp \
    $$APP_SRCPATH/dialog_node.cpp

HEADERS  += \
    $$APP_INCPATH/mainwindow.h \
    $$APP_INCPATH/dbwindow.h \
    $$APP_INCPATH/dbcport.h \
    $$APP_INCPATH/gbldata.h \
    $$APP_INCPATH/dialog_network.h \
    $$APP_INCPATH/deltamodel.h \
    $$APP_INCPATH/dialog_message.h \
    $$APP_INCPATH/dialog_signal.h \
    $$APP_INCPATH/ccrashstack.h \
    $$APP_INCPATH/dialog_ecu_ecu.h \
    $$APP_INCPATH/dialog_node.h

FORMS    += \
    $$APP_SRCPATH/mainwindow.ui \
    $$APP_SRCPATH/dbwindow.ui \
    $$APP_SRCPATH/dialog_network.ui \
    $$APP_SRCPATH/dialog_message.ui \
    $$APP_SRCPATH/dialog_signal.ui \
    $$APP_SRCPATH/dialog_ecu_ecu.ui \
    $$APP_SRCPATH/dialog_node.ui

RESOURCES += \
    $$APP_SRCPATH/dbcBrowser.qrc

RC_FILE += $$APP_SRCPATH/dbcBrowser.rc

#DEFINES += TRY_DELTA_MODEL SUPPORT_NETWORK_SIGNAL
DEFINES += SUPPORT_NETWORK_SIGNAL
QMAKE_CXXFLAGS_WARN_ON += -Wno-unused-parameter -Wno-unused-variable

