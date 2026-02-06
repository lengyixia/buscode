QT -= gui

TEMPLATE = lib
DEFINES += DEBUSVBFDOWNLOADERLIB_LIBRARY

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    debusvbfdownloaderlib.cpp \
    ecudownloader.cpp \
    vbfdownloadermanager.cpp

HEADERS += \
    DebusVBFDownloaderLib_global.h \
    debusvbfdownloaderlib.h \
    ecudownloader.h \
    vbfdownloaderdefine.h \
    vbfdownloadermanager.h

include(../common.pri)

LIBS += -L$$lib_out_dir \
        -lDebusVbfParser \
        -lDeBusComLib \
        -lDeBusDoIp

INCLUDEPATH += $$PWD/../DebusVbfParser
INCLUDEPATH += $$PWD/../DeBusComLib/publicheader
INCLUDEPATH += $$PWD/../DeBusDoip

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

DISTFILES +=
