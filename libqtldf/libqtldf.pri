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

    LIBS +=  -L$$PROJECT_LIBDIR -l$$LIB_NAME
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
