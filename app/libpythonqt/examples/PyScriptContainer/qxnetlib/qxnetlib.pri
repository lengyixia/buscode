
QT += concurrent

QXNETLIB_SRCPATH = $$PWD
PROJECT_LIBDIR = $$DESTDIR
PROJECT_BINDIR = $$DESTDIR

message($$PROJECT_BINDIR)

LIBQXNET_NAME = $$qtLibraryTarget(qxnetlib)

INCLUDEPATH += $$QXNETLIB_SRCPATH

!qxnetlib-buildlib{
    #DEFINES += LOG4QT_IMPORTS
    LIBS +=  -L$$PROJECT_LIBDIR -l$$LIBQXNET_NAME
} else {

    QT += network

    !contains(DEFINES, QXNETLIB_STATIC) {
        DEFINES += XNL_LIBRARY
    }

    INCLUDEPATH += $$PWD/../thirdparty/concurrentqueue

    SOURCES += \
        $$PWD/comutils.cpp \
        $$PWD/ecuresource.cpp \
        $$PWD/globalconstants.cpp \
        $$PWD/ienginebackend.cpp \
        $$PWD/inetclient.cpp \
        $$PWD/hal.cpp \
        $$PWD/framedispatcher.cpp \
        $$PWD/network.cpp \
        $$PWD/netframe.cpp \
        $$PWD/frframe.cpp \
        $$PWD/framedecoder.cpp

    HEADERS += \
        $$PWD/comutils.h \
        $$PWD/ecuresource.h \
        $$PWD/ecutypes.h \
        $$PWD/qxnetlib_global.h \
        $$PWD/globalconstants.h \
        $$PWD/ienginebackend.h \
        $$PWD/ienginebackend_p.h \
        $$PWD/inetclient.h \
        $$PWD/inetclient_p.h \
        $$PWD/hal.h \
        $$PWD/log.h \
        $$PWD/framedispatcher.h \
        $$PWD/network.h \
        $$PWD/netframe.h \
        $$PWD/frframe.h \
        $$PWD/framedecoder.h \
        $$PWD/typedebug.h

}

HEADERS += \
    $$PWD/canframe.h \
    $$PWD/logwriter.h

SOURCES += \
    $$PWD/canframe.cpp \
    $$PWD/logwriter.cpp

