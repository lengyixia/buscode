

TEMPLATE = lib
CONFIG += libqtdbc-buildlib

QT -= gui
include(libqtfibex.pri)
include(sorcefile.pri)
include($$PWD/../common.pri)


#CONFIG += debug_and_release build_all
CONFIG += skip_target_version_ext


DEFINES += F_NO_DEBUG

HEADERS += \
    inc/flexrayArxmlParser/autosararxmlparser.h

SOURCES += \
    inc/flexrayArxmlParser/autosararxmlparser.cpp

INCLUDEPATH += $$(XML2_INCLUDE)

LIBS += -L$$(XML2_LIB) \
        -llibxml2-2 \

LIBS +=   -lws2_32 \

LIBS += -L$$(GZLIB) \
        -lzlib1

LIBS += -L$$(ICONVLIB) \
        -llibiconv-2
