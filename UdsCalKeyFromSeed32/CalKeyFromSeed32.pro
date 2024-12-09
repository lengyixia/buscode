TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        main.cpp

HEADERS += \
    std_dllapi.h \
    log.h

include($$PWD/../common.pri)

TARGET += CalKeyFromSeed32
