QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = DyUdsDownloader

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    aboutdialog.cpp \
    activemessageconfigdialog.cpp \
    activeperiodicmessage.cpp \
    ecudownloader.cpp \
    fillstartaddressdialog.cpp \
    firmwareflashinglogviewerdialog.cpp \
    flashingfileconfigdialog.cpp \
    hexeditdialog.cpp \
    hexitemmodel.cpp \
    hextableview.cpp \
    hierarchicalheaderview.cpp \
    logwriter.cpp \
    main.cpp \
    mainwindow.cpp \
    programesettingdialog.cpp \
    projectloader.cpp \
    projectsaver.cpp \
    serviceconfigbeforeandafterdialog.cpp \
    udschannelparametersettingdialog.cpp \
    vbffilemanagerdialog.cpp

HEADERS += \
    aboutdialog.h \
    activemessageconfigdialog.h \
    activeperiodicmessage.h \
    ecudownloader.h \
    fillstartaddressdialog.h \
    firmwareflashinglogviewerdialog.h \
    flashingfileconfigdialog.h \
    hexeditdialog.h \
    hexitemmodel.h \
    hextableview.h \
    hierarchicalheaderview.h \
    logwriter.h \
    programesettingdialog.h \
    projectloader.h \
    projectsaver.h \
    globaldefine.h \
    mainwindow.h \
    projectloader.h \
    serviceconfigbeforeandafterdialog.h \
    udschannelparametersettingdialog.h \
    vbffilemanagerdialog.h

FORMS += \
    aboutdialog.ui \
    activemessageconfigdialog.ui \
    ecudownloader.ui \
    fillstartaddressdialog.ui \
    firmwareflashinglogviewerdialog.ui \
    flashingfileconfigdialog.ui \
    hexeditdialog.ui \
    mainwindow.ui \
    programesettingdialog.ui \
    serviceconfigbeforeandafterdialog.ui \
    udschannelparametersettingdialog.ui \
    vbffilemanagerdialog.ui


include(../common.pri)

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES +=

RESOURCES += \
    Icon.qrc

RC_ICONS=resource/ico/VBFDownload_ico.ico

LIBS += -L$$lib_out_dir \
        -lDebusVbfParser \
        -lDeBusComLib \
        -lDebusUdsDownloaderLib

INCLUDEPATH += $$PWD/../DebusVbfParser
INCLUDEPATH += $$PWD/../DeBusComLib/publicheader
INCLUDEPATH += $$PWD/../DebusUdsDownloaderLib/public
