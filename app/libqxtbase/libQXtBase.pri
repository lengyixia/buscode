# A. build library
# - Add directory to SUBDIRS
#
# B. use library
# - include <libName>.pri
#

LIB_SRCPATH     = $$PWD
PROJECT_LIBDIR = $$DESTDIR
PROJECT_BINDIR = $$DESTDIR

#TEMPLATE += fakelib
LIB_NAME = $$qtLibraryTarget(libQxtBase)
#TEMPLATE -= fakelib

INCLUDEPATH += $$LIB_SRCPATH

!libqxtbase-buildlib{
# If the library has been pre-built, then we should only link with it

    #DEFINES += LIB_IMPORTS
    LIBS +=  -L$$PROJECT_LIBDIR -l$$LIB_NAME
}else{
# If the library will be compiled into the final binary, LIB_STATIC should be defined and the directory must be removed from libs qmake file

    unix:!macx{
        # linux only
        QMAKE_CXX = ccache g++
    }
    
    win32 {
        # windows only
        QMAKE_CXXFLAGS += -march=i686
    }
    
    !contains(DEFINES, LIB_STATIC) {
        DEFINES += LIB_LIBRARY
        DEFINES += QLIBDBC_LIBRARY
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


