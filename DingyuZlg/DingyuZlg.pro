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

win32: LIBS += -L$$PWD/./ -lwizbus_lib

INCLUDEPATH += $$PWD/publicheader
DEPENDPATH += $$PWD/publicheader
