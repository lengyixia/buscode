TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle
CONFIG -= qt

DEFINES += SPXLIB_LIBRARY

TARGET = dyzlglib
TEMPLATE = lib

SOURCES += \
        private/dytozlgmng.cpp \
        private/globalfunction.cpp \
        private/zlgcan.cpp

HEADERS += \
    publicheader/canframe.h \
    publicheader/config.h \
    publicheader/dytozlgmng.h \
    publicheader/globalfunction.h \
    publicheader/typedef.h \
    publicheader/zlgcan.h

INCLUDEPATH += $$PWD/../DeBusComLib/publicheader/oldapi
DEPENDPATH += $$PWD/../DeBusComLib/publicheader/oldapi
INCLUDEPATH += $$PWD/../DeBusComLib/publicheader
DEPENDPATH += $$PWD/../DeBusComLib/publicheader

INCLUDEPATH += $$PWD/publicheader
DEPENDPATH += $$PWD/publicheader

INCLUDEPATH += $$PWD/private
DEPENDPATH += $$PWD/private

#INCLUDEPATH += $$PWD/../wizbuslib/publicheader

include($$PWD/../common.pri)

LIBS += -L$$lib_out_dir \
        -lDeBusComLib    \

#win32: LIBS += -L$$PWD/../../make-out/x64/debug/bin/ -lwizbus_lib
win32: LIBS += -L$$APP_LIB_PATH/ -lDeBusComLib

QMAKE_LFLAGS += -Wl,-kill-at
