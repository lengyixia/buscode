# A. build library
# - Add directory to SUBDIRS
#
# B. use dynamic library
# - include <libName>.pri
#
# C. compile library to a static linked binary
# - CONFIG += <libName>-buildlib
# - DEFINES += LIB_STATIC
# - include <libName>.pri
#

LIB_SRCPATH     = $$PWD
PROJECT_LIBDIR = $$DESTDIR
PROJECT_BINDIR = $$DESTDIR

LIB_NAME = $$qtLibraryTarget(libQtLdf)

!libqtldf-buildlib{
#    INCLUDEPATH += $$LIB_SRCPATH
#    INCLUDEPATH += $$LIB_SRCPATH/inc

    LIBS +=  -L$$PWD -llibQtLdfd
} else {
    INCLUDEPATH += $$LIB_SRCPATH
    INCLUDEPATH += $$LIB_SRCPATH/inc

    unix:!macx{
        # linux only
        QMAKE_CXX = ccache g++
    }

    win32 {
        # windows only
        QMAKE_CXXFLAGS += -march=i686
    }

    !contains(DEFINES, LIB_STATIC) {
        DEFINES += LIBQTLDF_LIBRARY
    }

    LIB_VERSION_MAJOR   = 1
    LIB_VERSION_MINOR   = 0
    LIB_VERSION_RELEASE = 0
    LIB_VERSION_PATCH   = 0

    LIB_VERSION = '\\"$${LIB_VERSION_MAJOR}.$${LIB_VERSION_MINOR}.$${LIB_VERSION_RELEASE}\\"'
    DEFINES += LIB_VERSION_STR=\"$${LIB_VERSION}\"
    DEFINES += LIB_VERSION_MAJOR=$${LIB_VERSION_MAJOR}
    DEFINES += LIB_VERSION_MINOR=$${LIB_VERSION_MINOR}
    DEFINES += LIB_VERSION_PATCH=$${LIB_VERSION_PATCH}


}

#INCLUDEPATH += $$PWD
#DEPENDPATH += $$PWD

#SOURCES += \
#        $$PWD/inc/LdfHandle.cpp \
#        $$PWD/inc/LdfFile.cpp \
#        $$PWD/inc/LdfFrame.cpp \
#        $$PWD/inc/LdfNetwork.cpp \
#        $$PWD/inc/LdfNode.cpp \
#        $$PWD/inc/LdfSigEncodingRule.cpp \
#        $$PWD/inc/LdfSignal.cpp \
#        $$PWD/inc/LdfConstants.cpp \
#        $$PWD/inc/MyUtility.cpp \
#        $$PWD/inc/LdfScheduleTable.cpp

#HEADERS += \
#        $$PWD/inc/libqtldf_global.h \
#        $$PWD/inc/vector_ldf_export.h \
#        $$PWD/inc/LdfHandle.h \
#        $$PWD/inc/LdfFile.h \
#        $$PWD/inc/LdfFrame.h \
#        $$PWD/inc/LdfNetwork.h \
#        $$PWD/inc/LdfNode.h \
#        $$PWD/inc/LdfSigEncodingRule.h \
#        $$PWD/inc/LdfSignal.h \
#        $$PWD/inc/LdfTypes.h \
#        $$PWD/inc/platform.h \
#        $$PWD/inc/LdfConstants.h \
#        $$PWD/inc/MyUtility.h \
#        $$PWD/inc/LdfScheduleTable.h
