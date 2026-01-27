TEMPLATE = app
CONFIG += c++11
CONFIG -= app_bundle
CONFIG -= qt
CONFIG -= console

SOURCES += \
        main.cpp \
        utils.cpp

HEADERS += \
    std_dllapi.h \
    log.h \
    utils.h

include($$PWD/../common.pri)

TARGET += CalKeyFromSeed32
