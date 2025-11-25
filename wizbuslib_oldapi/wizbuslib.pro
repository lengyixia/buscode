#-------------------------------------------------
#
# Project created by QtCreator 2019-06-30T14:38:56
#
#-------------------------------------------------

QT       -= gui

CONFIG += c++17
CONFIG -= qt

TARGET = wizbus_lib
TEMPLATE = lib

CONFIG += dynamic

DEFINES += WIZBUS_LIBRARY

DEFINES += QT_DEPRECATED_WARNINGS
gcc {
QMAKE_CXXFLAGS_WARN_ON += -Wno-unused-parameter -Wno-unused-variable
QMAKE_CXXFLAGS_WARN_ON += -Wno-unused-function
}
msvc {
DEFINES += _WINSOCK_DEPRECATED_NO_WARNINGS

#stdcall
QMAKE_CXXFLAGS += /Zi
QMAKE_LFLAGS += /DEBUG /OPT:REF
}

unix {
    target.path = /usr/lib
    INSTALLS += target

}

#DISTFILES += \
#    app_version.h.in
#QMAKE_SUBSTITUTES += $$PWD/app_version.h.in

TOPSRCDIR   = $$PWD
TOPBUILDDIR = $$shadowed($$PWD)

INCLUDEPATH += $$TOPBUILDDIR

include(wizbuslib.pri)

win32-msvc*: {
    QMAKE_CFLAGS *= /utf-8
    QMAKE_CXXFLAGS *= /utf-8
    DEFINES+= _WINSOCKAPI_
    message(msvc)
}
include($$PWD/../common.pri)

INCLUDEPATH += $$PWD/../SDeviceLib/publicheader

LIBS += -L$${fin_out_dir} \
        -lSDevXcplib


