QT -= gui

TEMPLATE = lib
DEFINES += DEBUSVBFDOWNLOADERLIB_LIBRARY

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    private/debusudsdownloaderlib.cpp \
    private/ecudownloader.cpp \
    private/vbfdownloadermanager.cpp

HEADERS += \
    public/DebusUdsDownloaderLib_global.h \
    private/ecudownloader.h \
    private/vbfdownloadermanager.h \
    public/debusudsdownloaderlib.h \
    public/udsdownloaderdefine.h

include(../common.pri)

LIBS += -L$$lib_out_dir \
        -lDebusVbfParser \
        -lDeBusComLib \
        -lDeBusDoIp

INCLUDEPATH += $$PWD/public
INCLUDEPATH += $$PWD/private
INCLUDEPATH += $$PWD/../DebusVbfParser
INCLUDEPATH += $$PWD/../DeBusComLib/publicheader
INCLUDEPATH += $$PWD/../DeBusDoip

INCLUDEPATH += $$(FMT_LIB)/include

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

DISTFILES +=
